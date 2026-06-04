#ifndef __MEMORY_MAP_H__
#define __MEMORY_MAP_H__

/*
 * Single source of truth for the standalone M487 lwIP web server demo.
 *
 * Keep the following items aligned with this header:
 * 1. AP Keil RO-base/RW-base
 * 2. AP Keil memory region size
 */

#define SRAM_BASE_ADDR                   (0x20000000UL)
#define SRAM_SIZE_BYTES                  (0x00028000UL)
#define SRAM_END_ADDR                    (SRAM_BASE_ADDR + SRAM_SIZE_BYTES)

#define APROM_BASE_ADDR                  (0x00000000UL)
#define APROM_SIZE_BYTES                 (0x00080000UL)
#define APROM_END_ADDR                   (APROM_BASE_ADDR + APROM_SIZE_BYTES)

#define APP_START_ADDR                   (APROM_BASE_ADDR)
#define APP_SIZE_BYTES                   (APROM_SIZE_BYTES)
#define APP_END_ADDR                     (APROM_END_ADDR)

#define APP_SRAM_BASE                    (SRAM_BASE_ADDR)
#define APP_SRAM_SIZE                    (SRAM_SIZE_BYTES)

#endif /* __MEMORY_MAP_H__ */
