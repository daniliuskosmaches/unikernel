//
// Created by nazar on 07.03.26.
//

#ifndef UNIKERNEL_IDT_H
#define UNIKERNEL_IDT_H


#include <stdint.h>

struct IDTEntry {
    uint16_t base_low;
    uint16_t sel;
    uint8_t  always0;
    uint8_t  flags;
    uint16_t base_high;
} __attribute__((packed));

struct IDTPtr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

class IDT {
public:
    static void init();
private:
    static void set_gate(uint8_t num, uint32_t base, uint16_t sel, uint8_t flags);
};


#endif //UNIKERNEL_IDT_H