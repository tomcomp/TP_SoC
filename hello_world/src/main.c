/******************************************************************************
* Copyright (C) 2023 Advanced Micro Devices, Inc. All Rights Reserved.
* SPDX-License-Identifier: MIT
******************************************************************************/
/*
 * helloworld.c: simple test application
 *
 * This application configures UART 16550 to baud rate 9600.
 * PS7 UART (Zynq) is not initialized by this application, since
 * bootrom/bsp configures it to baud rate 115200
 *
 * ------------------------------------------------
 * | UART TYPE   BAUD RATE                        |
 * ------------------------------------------------
 *   uartns550   9600
 *   uartlite    Configurable only in HW design
 *   ps7_uart    115200 (configured by bootrom/bsp)
 */

#include <stdio.h>

#include "xgpio.h"
#include "sleep.h"

#include "platform.h"
#include "xil_printf.h"


#define LEDS_CHANNEL 2
#define SWITCHES_CHANNEL 1


XGpio Leds_Gpio;
XGpio Switches_Gpio;

/**
 * @brief Allume une LED sur deux (motif 0b1010...1010).
 */
void testLeds(){
    u32 pattern = 0x5555; // 0101 0101 0101 0101

    XGpio_DiscreteWrite(&Leds_Gpio, LEDS_CHANNEL, pattern);

}

/**
 * @brief Affiche l’état des LEDs selon l’état des switches.
 */
void switch2leds() {
    u32 switch_state;
    
    switch_state = XGpio_DiscreteRead(&Switches_Gpio, SWITCHES_CHANNEL);

    XGpio_DiscreteWrite(&Leds_Gpio, LEDS_CHANNEL, switch_state);
}

/**
 * @brief Réalise un chenillard avec les 16 LEDs (une seule LED allumée qui rebondit sur les extrémités).
 */
void Cheniller() {
    u32 led_state;
    int direction = 1; // 1: vers la gauche, -1: vers la droite (rebond)
    int max_leds = 16;
    int delay_us = 100000;

    led_state = 0x0001;
    XGpio_DiscreteWrite(&Leds_Gpio, LEDS_CHANNEL, led_state);
    usleep(delay_us);

    while (1) {
        if (direction == 1) {
            if ((led_state & (1 << (max_leds - 1))) != 0) {
                direction = -1;
            }
            led_state <<= 1;

            if (direction == -1) {
                led_state >>= 2;
            }
        } else { 
            if ((led_state & 0x0001) != 0) {
                direction = 1;
            }
            led_state >>= 1;
            if (direction == 1) {
                led_state <<= 2;
            }
        }

        XGpio_DiscreteWrite(&Leds_Gpio, LEDS_CHANNEL, led_state);
        usleep(delay_us);
    }
}

int main()
{
    init_platform();

    print("===== Starting main.c =====");

    XGpio_Initialize(&Leds_Gpio, 1);
    XGpio_SetDataDirection(&Leds_Gpio, LEDS_CHANNEL, 0x0000);

    XGpio_Initialize(&Switches_Gpio, 2);
    XGpio_SetDataDirection(&Switches_Gpio, SWITCHES_CHANNEL, 0xFFFF);

    print("Initialisation GPIO reussie. Debut des tests.\n\r");

    testLeds();
    // switch2leds();
    // Cheniller();

    cleanup_platform();
    return 0;
}
