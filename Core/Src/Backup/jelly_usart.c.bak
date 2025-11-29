#include "jelly_usart.h"
#include "jelly_usb.h"
#include "jelly_system.h"

extern UART_HandleTypeDef huart1;
extern jelly_system_t sys;

// Single-byte receive buffer (UART IRQ handler fills this)
static uint8_t usart_rx_byte;

// ----------------------------------------------------

void jelly_usart_init(void)
{
    sys.usart.enabled = 1;  // default enabled (can be changed by config)

    HAL_UART_Receive_IT(&huart1, &usart_rx_byte, 1);
    sys.usart.rx_ready = 0;
    sys.usart.rx_len = 0;
}

// ----------------------------------------------------

void jelly_usart_poll(void)
{
    if (!sys.usart.enabled) return;

    if (sys.usart.rx_ready)
    {
        // Forward received packet to same parser used by USB
        //jelly_protocol_parse(sys.usart.rx_buf, sys.usart.rx_len);

        sys.usart.rx_ready = 0;
        sys.usart.rx_len = 0;
    }
}

// ----------------------------------------------------

void jelly_usart_send(const uint8_t *data, uint16_t len)
{
    if (!sys.usart.enabled) return;

    HAL_UART_Transmit(&huart1, (uint8_t*)data, len, HAL_MAX_DELAY);
}

// ----------------------------------------------------
// Called from the HAL UART receive interrupt
// ----------------------------------------------------

void jelly_usart_receive_callback(uint8_t byte)
{
    if (!sys.usart.enabled) return;

    if (sys.usart.rx_len < JELLY_USART_RX_BUF_SIZE)
    {
        sys.usart.rx_buf[sys.usart.rx_len++] = byte;
    }

    // Simple example: end packet on newline (optional)
    // You will replace this with the binary framing parser.

    if (byte == '\n')
    {
        sys.usart.rx_ready = 1;
    }

    // Re-arm read
    HAL_UART_Receive_IT(&huart1, &usart_rx_byte, 1);
}
