//
// Created by nazar on 07.03.26.
//

#include "include/kmain.h"



extern "C" void kmain() {

    volatile char* video_memory = (volatile char*)0xB8000;

    const char* msg = "PIKO OS: High-Performance Kernel Loaded!";
    int i = 0;

    while (msg[i] != '\0') {
        video_memory[i * 2] = msg[i];
        video_memory[i * 2 + 1] = 0x0F;
        i++;
    }


    for(;;);
}