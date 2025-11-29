#ifndef JELLY_SD_H
#define JELLY_SD_H

#include "main.h"
#include "jelly_system.h"
#include "fatfs.h"

typedef struct {
    uint8_t mounted;
    uint8_t logging_enabled;
    FIL logfile;
} JellySDState;

void jelly_sd_init(JellySDState *sd);
void jelly_sd_update(JellySDState *sd);
void jelly_sd_write_frame(JellySDState *sd, const uint8_t *buf, uint32_t len);
void jelly_sd_close(JellySDState *sd);

#endif
