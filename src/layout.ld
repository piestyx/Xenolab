/* Linux x86-64. Keep the ELF headers in the first text page. The
   read-only tables start on a fresh page. As with ld's default data
   segment, skip one virtual page to keep writes away from constants
   without padding the file a second time. */
ENTRY(_start)
PHDRS {
    code PT_LOAD FILEHDR PHDRS FLAGS(5);
    tables PT_LOAD FLAGS(4);
    state PT_LOAD FLAGS(6);
    stack PT_GNU_STACK FLAGS(6);
}
SECTIONS {
    . = 0x400000 + SIZEOF_HEADERS;
    .text : { *(.text .text.*) } :code
    . = ALIGN(4096);
    .rodata : { *(.rodata .rodata.*) } :tables
    . += 4096;
    .data : { *(.data .data.*) } :state
    .bss : { *(.bss .bss.*) } :state
}
