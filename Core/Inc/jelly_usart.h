#ifndef JELLY_USART_H
#define JELLY_USART_H

#include "main.h"
#include "jelly_system.h"



void jelly_usart_init(void);
void jelly_usart_poll(void);
void jelly_usart_send(const uint8_t *data, uint16_t len);
void jelly_usart_receive_callback(uint8_t byte);

#endif
