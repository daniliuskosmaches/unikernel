//
// Created by nazar on 07.03.26.
//

#include "include/gdt.h"
#include <stdint.h>

static GDTEntry gdt_entries[3];
static GDTPtr   gdt_ptr;

extern "C" void gdt_flush(uint32_t);

void GDT::set_gate(int num, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran) {
    gdt_entries[num].base_low    = (base & 0xFFFF);
    gdt_entries[num].base_middle = (base >> 16) & 0xFF;
    gdt_entries[num].base_high   = (base >> 24) & 0xFF;

    gdt_entries[num].limit_low   = (limit & 0xFFFF);
    gdt_entries[num].granularity = (limit >> 16) & 0x0F;

    gdt_entries[num].granularity |= gran & 0xF0;
    gdt_entries[num].access      = access;
}


void GDT::init() {
    // Вычисляем лимит правильно (размер всей таблицы минус 1)
    gdt_ptr.limit = (uint16_t)(sizeof(GDTEntry) * 3) - 1;
    // Берем адрес массива записей
    gdt_ptr.base  = (uint32_t)(uintptr_t)&gdt_entries;

    // Очищаем и заполняем дескрипторы
    set_gate(0, 0, 0, 0, 0);                // Null segment
    set_gate(1, 0, 0xFFFFFFFF, 0x9A, 0xCF); // Code segment: Base 0, Limit 4GB, Type: Code/Exec/Read, Ring 0
    set_gate(2, 0, 0xFFFFFFFF, 0x92, 0xCF); // Data segment: Base 0, Limit 4GB, Type: Data/Read/Write, Ring 0


    gdt_flush(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&gdt_ptr)));
}