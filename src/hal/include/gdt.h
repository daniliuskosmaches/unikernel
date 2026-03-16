//
// Created by nazar on 07.03.26.
//

#ifndef UNIKERNEL_HDT_H
#define UNIKERNEL_HDT_H
#include <stdint.h>



struct GDTEntry {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t  base_middle;
    uint8_t  access;
    uint8_t  granularity;
    uint8_t  base_high;
} __attribute__((packed));


struct GDTPtr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

class GDT {
public:
    static void init();
private:
    static void set_gate(int num, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran);
};


#endif //UNIKERNEL_HDT_H