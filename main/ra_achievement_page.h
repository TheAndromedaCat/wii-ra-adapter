#ifndef RA_ACHIEVEMENT_PAGE_H
#define RA_ACHIEVEMENT_PAGE_H
/*
 * Versioned, read-only achievement paging transport, intended for the
 * paused-console UI. This DOES NOT patch Nintendo's HOME Menu.
 *
 * GET_ACH_PAGE command (0x0C): request = BE16(page) + u8(nonce).
 * The nonce lets the reader request an updated snapshot of the same page.
 * Reply: existing ra_esp_header_t followed by the fixed-size payload below.
 * All numeric multibyte fields in payload are big-endian.
 *
 * The producer serves only a prebuilt cache; on a miss it reports BUSY.
 * No rc_client calls, allocation or HTTP on the EXI worker task.
 */
#include <stdint.h>
#define RA_CMD_GET_ACH_PAGE 0x0C
#define RA_ACH_PAGE_VERSION 1
#define RA_ACH_PAGE_SIZE 2
#define RA_ACH_TITLE_BYTES 40
#define RA_ACH_DESC_BYTES 56
#define RA_ACH_PAGE_READY 1u

typedef struct __attribute__((packed)) {
    uint8_t id_be[4];
    uint8_t points_be[2];
    uint8_t unlocked;
    uint8_t percent; /* 0..100, or 0 when not measured */
    char title[RA_ACH_TITLE_BYTES]; /* zero-terminated, truncated UTF-8 */
    char description[RA_ACH_DESC_BYTES]; /* zero-terminated, truncated UTF-8 */
} ra_ach_page_entry_t;

typedef struct __attribute__((packed)) {
    uint8_t version;
    uint8_t flags; /* bit 0: READY; otherwise retry; other bits reserved */
    uint8_t page_be[2];
    uint8_t total_be[2];
    uint8_t count; /* <= RA_ACH_PAGE_SIZE */
    uint8_t nonce; /* echoes request nonce */
    ra_ach_page_entry_t entries[RA_ACH_PAGE_SIZE];
} ra_ach_page_t;

static inline uint16_t ra_ach_read_be16(const uint8_t x[2]) {
    return (uint16_t)((uint16_t)x[0] << 8 | x[1]);
}
static inline uint32_t ra_ach_read_be32(const uint8_t x[4]) {
    return ((uint32_t)x[0] << 24) | ((uint32_t)x[1] << 16)
         | ((uint32_t)x[2] << 8) | x[3];
}
static inline void ra_ach_write_be16(uint8_t x[2], uint16_t v) {
    x[0] = (uint8_t)(v >> 8); x[1] = (uint8_t)v;
}
static inline void ra_ach_write_be32(uint8_t x[4], uint32_t v) {
    x[0] = (uint8_t)(v >> 24); x[1] = (uint8_t)(v >> 16);
    x[2] = (uint8_t)(v >> 8); x[3] = (uint8_t)v;
}
#endif
