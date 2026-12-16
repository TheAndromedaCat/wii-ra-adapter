.section .rodata
.balign 32
.global ra_logo_bytes
ra_logo_bytes:
.incbin "../assets/logo_runtime.rgba"
.balign 32
.global ra_font_bytes
ra_font_bytes:
.incbin "../assets/verdana_bitmap.bin"
