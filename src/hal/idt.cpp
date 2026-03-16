//
// Created by nazar on 07.03.26.
//

#include "include/idt.h"

#include <string.h>

static IDTEntry idt_entries[256];
static IDTPtr   idt_ptr;

extern "C" void idt_flush(uint32_t);

void IDT::set_gate(uint8_t num, uint32_t base, uint16_t sel, uint8_t flags) {
    idt_entries[num].base_low = base & 0xFFFF;
    idt_entries[num].base_high = (base >> 16) & 0xFFFF;
    idt_entries[num].sel = sel;
    idt_entries[num].always0 = 0;
    // 0x8E = 10001110 (Present, Ring 0, 32-bit Interrupt Gate)
    idt_entries[num].flags = flags;
}

void IDT::init() {
    idt_ptr.limit = sizeof(IDTEntry) * 256 - 1;
    idt_ptr.base  = (uint32_t)&idt_entries;

    memset(&idt_entries, 0, sizeof(IDTEntry) * 256);

    // Здесь мы позже добавим указатели на функции-обработчики (ISR)

    idt_flush((uint32_t)&idt_ptr);
}