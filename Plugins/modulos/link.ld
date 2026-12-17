ENTRY(run)
SECTIONS {
 . = 4096;
 .image : { *(.start) *(.text*) *(.rodata*) *(.srodata*) *(.data*) *(.sdata*) }
 .zero : { *(.bss*) *(.sbss*) }
 ASSERT(SIZEOF(.zero) < 256, "bss")
}
