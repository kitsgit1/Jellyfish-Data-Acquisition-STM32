#ifndef JELLY_USB_H
#define JELLY_USB_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "jelly_system.h"

/*
 * Jelly USB module - public API
 *
 * Place this header in Core/Inc/.
 *
 * See documentation: /mnt/data/Jellyfish Digitizer Documentation.docx
 */

/* Message types (protocol) */
#define JELLY_MSG_ADC_FRAME          0x01
#define JELLY_MSG_STATUS             0x02
#define JELLY_MSG_METADATA           0x03

#define JELLY_CMD_START              0x10
#define JELLY_CMD_STOP               0x11
#define JELLY_CMD_SELECT_PIXEL       0x12
#define JELLY_CMD_SET_PARAM          0x13
#define JELLY_CMD_REQUEST_RESEND     0x14

#define JELLY_MSG_ACK                0x20
#define JELLY_MSG_NACK               0x21
#define JELLY_MSG_HEARTBEAT          0xFF

/* Packet framing constants */
#define JELLY_SYNC_WORD              0xA5A55A5Au
#define JELLY_FOOTER_WORD            0x55AAu

/* Header/trailer sizes (bytes) */
#define JELLY_HEADER_SIZE            (4 + 1 + 1 + 2 + 4 + 8 + 4)  // sync + type + ver + flags + seq + ts64 + payload_len
#define JELLY_TRAILER_SIZE           (4 + 2)                     // crc32 + footer16

/* Max sizes */
#define JELLY_MAX_PACKET_SIZE        (64*1024)   // guard - do not exceed USB STM32 limits
#define JELLY_MAX_PAYLOAD_SIZE       (JELLY_MAX_PACKET_SIZE - JELLY_HEADER_SIZE - JELLY_TRAILER_SIZE)

/* Public API */
void jelly_usb_init(void);
void jelly_usb_poll(void);

/* Called by usbd_cdc_if.c when data arrives from host (forward entire buffer as received) */
void jelly_usb_on_receive(uint8_t *buf, uint32_t len);

/* Send helpers */
int jelly_usb_send_frame(uint32_t seq, uint64_t timestamp_us, uint16_t gridN, const uint8_t *payload, uint32_t payload_len);
int jelly_usb_send_status(const char *fmt, ...);

/* Helper: compute CRC32 (exposed so other modules can use same CRC) */
uint32_t jelly_crc32(const uint8_t *data, size_t len);

#endif // JELLY_USB_H
