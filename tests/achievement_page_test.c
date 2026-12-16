#include "../main/ra_achievement_page.h"
#include <stddef.h>
#include <string.h>

typedef char page_size_must_be_216[(sizeof(ra_ach_page_t) == 216) ? 1 : -1];
typedef char entry_size_must_be_104[(sizeof(ra_ach_page_entry_t) == 104) ? 1 : -1];
typedef char payload_fits_256_bytes[(sizeof(ra_ach_page_t) <= 256) ? 1 : -1];

/* Run as a portable host unit test; also compile with PowerPC devkitPPC. */
int main(void) {
    ra_ach_page_t page;
    memset(&page, 0, sizeof(page));
    page.version = RA_ACH_PAGE_VERSION;
    page.flags = RA_ACH_PAGE_READY;
    page.count = RA_ACH_PAGE_SIZE;
    page.nonce = 0x81;
    ra_ach_write_be16(page.page_be, 0x1234);
    ra_ach_write_be16(page.total_be, 301);
    ra_ach_write_be16(page.entries[0].points_be, 50);
    ra_ach_write_be32(page.entries[0].id_be, 0x89abcdefu);
    page.entries[0].unlocked = 1;
    page.entries[0].percent = 100;
    memcpy(page.entries[0].title, "First achievement", 18);
    if (ra_ach_read_be16(page.page_be) != 0x1234) return 1;
    if (ra_ach_read_be16(page.total_be) != 301) return 2;
    if (ra_ach_read_be16(page.entries[0].points_be) != 50) return 3;
    if (ra_ach_read_be32(page.entries[0].id_be) != 0x89abcdefu) return 4;
    if (page.count != 2 || page.nonce != 0x81) return 5;
    return 0;
}
