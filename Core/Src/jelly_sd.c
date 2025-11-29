#include "jelly_sd.h"
#include "fatfs.h"
extern SD_HandleTypeDef hsd1;
extern FATFS fs;

void jelly_sd_init(JellySDState *sd)
{
    sd->mounted = 0;
    sd->logging_enabled = 0;

    if (f_mount(&fs, "", 1) == FR_OK) {
        sd->mounted = 1;

        // Create filename with timestamp or incrementing number
        f_open(&sd->logfile, "capture.bin", FA_WRITE | FA_CREATE_ALWAYS);

        sd->logging_enabled = 1;
    }
}

void jelly_sd_update(JellySDState *sd)
{
    // Optional periodic SD card checks
}

void jelly_sd_write_frame(JellySDState *sd, const uint8_t *buf, uint32_t len)
{
    if (!sd->mounted || !sd->logging_enabled) return;

    UINT bw;
    f_write(&sd->logfile, buf, len, &bw);
}

void jelly_sd_close(JellySDState *sd)
{
    if (sd->mounted && sd->logging_enabled) {
        f_close(&sd->logfile);
    }
}
