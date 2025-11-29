/*
 * jelly_usb.c
 *
 * Implements USB packetization for Jellyfish Digitizer:
 * - Builds/sends packets (header/payload/crc/footer)
 * - Parses incoming packets, verifies CRC, dispatches commands
 * - Handles CMD_REQUEST_RESEND by calling jelly_psram_resend_frame(seq)
 *
 * Drop into Core/Src/.
 *
 * See documentation: /mnt/data/Jellyfish Digitizer Documentation.docx
 */

#include "jelly_usb.h"
#include "jelly_psram.h"   // for resend implementation
#include "jelly_system.h"
#include "main.h"
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include "usbd_def.h"
#include "usbd_cdc.h"
#include "usbd_core.h"
#include "usbd_cdc_if.h"

/* Prefer CDC_Transmit_HS if available, otherwise CDC_Transmit_FS.
 * If your project uses other names, update the macro accordingly.
 * Even though the HS needs to be external, any FS calls are still
 * through the HS interface.
 */
extern uint8_t CDC_Transmit_HS(uint8_t *Buf, uint16_t Len);
extern uint32_t calc_crc32(const uint8_t *data, size_t length);
//extern uint8_t CDC_Transmit_FS(uint8_t *Buf, uint16_t Len);

static inline uint8_t _cdc_transmit(uint8_t *buf, uint16_t len) {
    // try HS first; if undefined at link time you'll need to adjust
    // Use weak linking style: prefer HS if present at link-time.
    // Many CubeMX projects use CDC_Transmit_FS instead.
    // If both exist, prefer HS for high-speed peripheral.
    // If one is not present the linker will error — adjust macro accordingly.
    //#ifdef USE_FULL_HSCDC
        return CDC_Transmit_HS(buf, len);
    //#else
        // default to FS if HS not explicitly defined
        // try HS; if runs into undefined symbol at link, change to CDC_Transmit_FS
        // We attempt HS first in case both exist.
        // If your project only has CDC_Transmit_HS define USE_FULL_HSCDC in project settings or change this file.
        //extern uint8_t CDC_Transmit_HS(uint8_t *Buf, uint16_t Len);
        //extern uint8_t CDC_Transmit_FS(uint8_t *Buf, uint16_t Len);
        // Prefer HS if it exists at runtime — we can't query symbols, so prefer FS to be safe.
        // Use CDC_Transmit_FS as default (most CubeMX projects generate FS unless you selected HS)
        //return CDC_Transmit_FS(buf, len);
    //#endif
}

/* Local state for parsing partial USB receives (we expect host to send full packets but
 * be defensive and support partial receives).
 */
#define PARSE_BUF_SZ 8192
static uint8_t parse_buf[PARSE_BUF_SZ];
static uint32_t parse_len = 0;

/* Rate limiting for resend requests to avoid loops */
#define RESEND_COOLDOWN_MS 200
static uint32_t last_resend_time_ms = 0;

/* Prototypes for static helpers */
//static int _send_raw_packet(const uint8_t *packet, uint32_t packet_len);
static int _build_and_send(uint8_t msgtype, uint32_t seq, uint64_t timestamp_us,
                           const uint8_t *payload, uint32_t payload_len);
static void _handle_command_packet(uint8_t cmd, uint8_t *payload, uint32_t payload_len, uint32_t seq,
                                   uint64_t ts, uint16_t flags, jelly_system_t *sys);

/* Initialize USB module (called from system init) */
void jelly_usb_init(void) {
    parse_len = 0;
    last_resend_time_ms = 0;
    // send an initial heartbeat or status
    jelly_usb_send_status("Jelly USB initialized");
}

/* Called periodically from main loop (optional housekeeping) */
void jelly_usb_poll(void) {
    // placeholder for tasks such as retransmit pending acks, etc.
}

/* Called by USBD CDC receive callback: buffer might contain multiple concatenated packets
 * or partial packets. We append to local parse buffer and try to parse full packets.
 */
void jelly_usb_on_receive(uint8_t *buf, uint32_t len) {
    if (len == 0) return;
    // append (if fits)
    if (parse_len + len > PARSE_BUF_SZ) {
        // Too much data — reset buffer to avoid overflow
        parse_len = 0;
        jelly_usb_send_status("USB parse buffer overflow - dropped");
        return;
    }
    memcpy(parse_buf + parse_len, buf, len);
    parse_len += len;

    // try to parse as many packets as possible
    uint32_t idx = 0;
    while (idx + JELLY_HEADER_SIZE + JELLY_TRAILER_SIZE <= parse_len) {
        // look for sync word at idx
        uint32_t sync = *(uint32_t*)(parse_buf + idx);
        if (sync != JELLY_SYNC_WORD) {
            // Try to find sync in the remaining buffer
            idx++;
            continue;
        }
        // we have sync at idx; ensure header fields available
        if (idx + JELLY_HEADER_SIZE > parse_len) break; // wait for more bytes
        uint8_t msgType = *(uint8_t*)(parse_buf + idx + 4);
        uint8_t version = *(uint8_t*)(parse_buf + idx + 5);
        uint16_t flags = *(uint16_t*)(parse_buf + idx + 6);
        uint32_t seq = *(uint32_t*)(parse_buf + idx + 8);
        uint32_t ts_lo = *(uint32_t*)(parse_buf + idx + 12);
        uint32_t ts_hi = *(uint32_t*)(parse_buf + idx + 16);
        uint64_t timestamp_us = ((uint64_t)ts_hi << 32) | (uint64_t)ts_lo;
        uint32_t payload_len = *(uint32_t*)(parse_buf + idx + 20);

        // sanity checks
        if (payload_len > JELLY_MAX_PAYLOAD_SIZE) {
            // malformed packet, skip this sync and continue
            jelly_usb_send_status("Malformed USB packet: payload too large %u", payload_len);
            idx += 4; // skip sync word and search again
            continue;
        }
        uint32_t full_len = JELLY_HEADER_SIZE + payload_len + JELLY_TRAILER_SIZE;
        if (idx + full_len > parse_len) {
            // wait for more bytes
            break;
        }
        // compute CRC over [msgtype..payload]
        uint8_t *crc_area = parse_buf + idx + 4; // msgType start
        size_t crc_area_len = (1 + 1 + 2 + 4 + 8 + 4) + payload_len;
        uint32_t crc_read = *(uint32_t*)(parse_buf + idx + JELLY_HEADER_SIZE + payload_len);
        uint16_t footer = *(uint16_t*)(parse_buf + idx + JELLY_HEADER_SIZE + payload_len + 4);

        uint32_t crc_calc = calc_crc32(crc_area, crc_area_len);

        if (crc_calc != crc_read || footer != JELLY_FOOTER_WORD) {
            // CRC or footer mismatch -> NACK the sequence
            jelly_usb_send_status("CRC/footer mismatch seq=%u (calc=0x%08lx read=0x%08lx footer=0x%04x)",
                                 seq, (unsigned long)crc_calc, (unsigned long)crc_read, (unsigned)footer);
            // Reply NACK to host
            uint8_t nack_payload[4];
            *(uint32_t*)nack_payload = seq;
            _build_and_send(JELLY_MSG_NACK, 0, 0, nack_payload, 4);
            // skip this packet
            idx += full_len;
            continue;
        }

        // packet validated; dispatch by type
        uint8_t *payload = parse_buf + idx + JELLY_HEADER_SIZE;
        switch (msgType) {
            case JELLY_CMD_START:
            case JELLY_CMD_STOP:
            case JELLY_CMD_SELECT_PIXEL:
            case JELLY_CMD_SET_PARAM:
            case JELLY_CMD_REQUEST_RESEND:
                // must hand to command handler (it may use jelly_psram_resend_frame etc)
                _handle_command_packet(msgType, payload, payload_len, seq, timestamp_us, flags, jelly_get_sys());
                break;
            default:
                jelly_usb_send_status("Unknown msgType 0x%02x", msgType);
                break;
        }

        // ACK the command for reliable control (ACK carries back the seq we processed)
        uint8_t ack_payload[4];
        *(uint32_t*)ack_payload = seq;
        _build_and_send(JELLY_MSG_ACK, seq, timestamp_us, ack_payload, sizeof(ack_payload));

        // advance idx
        idx += full_len;
    }

    // remove processed bytes from buffer
    if (idx > 0) {
        if (idx < parse_len) {
            memmove(parse_buf, parse_buf + idx, parse_len - idx);
        }
        parse_len -= idx;
    }
}

/* Build packet in memory and send via CDC. Thread-unsafe but main loop only uses it.
 * Returns 0 on success, -1 on error.
 */
static int _build_and_send(uint8_t msgtype, uint32_t seq, uint64_t timestamp_us,
                           const uint8_t *payload, uint32_t payload_len)
{
    if (payload_len > JELLY_MAX_PAYLOAD_SIZE) return -1;
    uint32_t total = JELLY_HEADER_SIZE + payload_len + JELLY_TRAILER_SIZE;
    if (total > JELLY_MAX_PACKET_SIZE) return -1;

    uint8_t *buf = (uint8_t*)malloc(total);
    if (!buf) return -1;
    uint32_t off = 0;
    // sync
    *(uint32_t*)(buf + off) = JELLY_SYNC_WORD; off += 4;
    // msg type + version
    buf[off++] = msgtype;
    buf[off++] = 1; // version
    // flags (2 bytes)
    *(uint16_t*)(buf + off) = 0; off += 2;
    // seq
    *(uint32_t*)(buf + off) = seq; off += 4;
    // timestamp low, high (we store lo then hi)
    *(uint32_t*)(buf + off) = (uint32_t)(timestamp_us & 0xFFFFFFFFu); off += 4;
    *(uint32_t*)(buf + off) = (uint32_t)((timestamp_us >> 32) & 0xFFFFFFFFu); off += 4;
    // payload length
    *(uint32_t*)(buf + off) = payload_len; off += 4;
    // payload
    if (payload_len && payload) {
        memcpy(buf + off, payload, payload_len);
        off += payload_len;
    }
    // crc32 over [msgtype..payload]
    uint32_t crc_area_len = (1 + 1 + 2 + 4 + 8 + 4) + payload_len;
    uint32_t crc = calc_crc32(buf + 4, crc_area_len);
    *(uint32_t*)(buf + off) = crc; off += 4;
    *(uint16_t*)(buf + off) = JELLY_FOOTER_WORD; off += 2;

    // transmit - chunk if necessary
    uint32_t sent = 0;
    uint8_t status = 0;
    // Many CDC implementations break large packets; for safety send header+payload+trailer as one if under FS max
    status = _cdc_transmit(buf, (uint16_t)off);
    free(buf);
    return (status == USBD_OK) ? 0 : -1;
}

/* Public: Send an ADC frame (used by ADC module after committing frame to PSRAM) */
int jelly_usb_send_frame(uint32_t seq, uint64_t timestamp_us, uint16_t gridN, const uint8_t *payload, uint32_t payload_len)
{
    // payload is raw frame (N*N uint32_t values or packed as agreed)
    return _build_and_send(JELLY_MSG_ADC_FRAME, seq, timestamp_us, payload, payload_len);
}

/* Public: send a human readable status (will be packaged as STATUS cmd) */
int jelly_usb_send_status(const char *fmt, ...)
{
    char msg[256];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(msg, sizeof(msg), fmt, ap);
    va_end(ap);
    return _build_and_send(JELLY_MSG_STATUS, 0, (uint64_t)HAL_GetTick(), (const uint8_t*)msg, (uint32_t)strlen(msg));
}

/* Command handler - lightweight dispatch
 * - For CMD_REQUEST_RESEND: calls jelly_psram_resend_frame(seq)
 * - For other commands: update local state via jelly_system_t if provided (we accept NULL as well)
 *
 * Payload formats (host->device):
 *  CMD_START: payload: uint8_t mode, uint16_t sample_count, uint32_t settle_us
 *  CMD_STOP: no payload
 *  CMD_SELECT_PIXEL: payload: uint16_t pixel_index
 *  CMD_SET_PARAM: custom param (id,value) - left for future
 *  CMD_REQUEST_RESEND: payload: uint32_t seq
 */
static void _handle_command_packet(uint8_t cmd, uint8_t *payload, uint32_t payload_len, uint32_t seq,
                                   uint64_t ts, uint16_t flags, jelly_system_t *sys)
{
    if (!payload) return;
    switch (cmd) {
        case JELLY_CMD_START:
            if (payload_len >= 5 ) {
                uint8_t mode = payload[0];
                uint16_t sample_count = *(uint16_t*)(payload + 1);
                uint32_t settle_us = *(uint16_t*)(payload + 3);
                // update system config if present
                if (sys) {
                    sys->sample_count = sample_count;
                    sys->settle_us = settle_us;
                    sys->acquisition_running = true;
                }
                jelly_usb_send_status("CMD_START mode=%u samples=%u settle=%u", mode, sample_count, settle_us);
            } else {
                jelly_usb_send_status("CMD_START malformed");
            }
            break;
        case JELLY_CMD_STOP:
            if (sys) sys->acquisition_running = false;
            jelly_usb_send_status("CMD_STOP");
            break;
        case JELLY_CMD_SELECT_PIXEL:
            if (payload_len >= 1 + 2) {
                uint16_t px = *(uint16_t*)(payload + 1);
                // call shift module (weak dependency) - optional
                extern void jelly_shift_set_electrode(uint32_t idx);
                jelly_shift_set_electrode(px);
                jelly_usb_send_status("CMD_SELECT_PIXEL %u", px);
            } else {
                jelly_usb_send_status("CMD_SELECT_PIXEL malformed");
            }
            break;
        case JELLY_CMD_SET_PARAM:
            // implement param parsing as needed
            jelly_usb_send_status("CMD_SET_PARAM not implemented");
            break;
        case JELLY_CMD_REQUEST_RESEND:
            if (payload_len >= 1 + 4) {
                uint32_t req_seq = *(uint32_t*)(payload + 1);
                uint32_t now = HAL_GetTick();
                if ((int32_t)(now - last_resend_time_ms) >= (int32_t)RESEND_COOLDOWN_MS) {
                    last_resend_time_ms = now;
                    int r = jelly_psram_resend_frame(req_seq);
                    if (r == 0) {
                        jelly_usb_send_status("Resent seq %u", req_seq);
                    } else {
                        jelly_usb_send_status("Resend seq %u not found", req_seq);
                        // NACK to indicate not found
                        uint8_t nack_payload[4];
                        *(uint32_t*)nack_payload = req_seq;
                        _build_and_send(JELLY_MSG_NACK, req_seq, HAL_GetTick(), nack_payload, 4);
                    }
                } else {
                    jelly_usb_send_status("Resend request throttled");
                }
            } else {
                jelly_usb_send_status("CMD_REQUEST_RESEND malformed");
            }
            break;
        default:
            jelly_usb_send_status("Unknown command 0x%02x", cmd);
            break;
    }
}
