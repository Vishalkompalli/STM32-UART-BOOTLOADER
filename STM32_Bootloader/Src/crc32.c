#include <stdint.h>
#include "crc32.h"

uint32_t crc32_init(void)
{
    return 0xFFFFFFFFU;
}

uint32_t crc32_update(uint32_t crc,
                      const uint8_t *data,
                      uint32_t length)
{
    uint32_t i;
    uint32_t j;

    for (i = 0; i < length; i++)
    {
        crc ^= data[i];

        for (j = 0; j < 8; j++)
        {
            if (crc & 1U)
            {
                crc = (crc >> 1) ^ 0xEDB88320U;
            }
            else
            {
                crc >>= 1;
            }
        }
    }

    return crc;
}

uint32_t crc32_finalize(uint32_t crc)
{
    return crc ^ 0xFFFFFFFFU;
}
