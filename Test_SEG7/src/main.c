#include <stdio.h>

#include "xgpio.h"
#include "sleep.h"
#include "xparameters.h"

#include "xil_printf.h"

XGpio Seg_Gpio;
XGpio Anode_Gpio;
XGpio Switches_Gpio;

#define SEG_CHANNEL 1
#define ANODE_CHANNEL 2
#define SWITCHES_CHANNEL 1

#define REFRESH_PERIOD_US 16000 

#define DIGIT_TIME_US     (REFRESH_PERIOD_US / 4)

// --- Table de Codage des Segments (Cathodes) ---
/*
 * La valeur est une constante de 8 bits pour allumer
 * le segment correspondant au chiffre hexadécimal 
 * Anode Commune : Mettre le bit du segment à '0' pour l'allumer.
*/

const u8 HEX_SEG_TABLE[16] = {
    //   0b0GFEDCBA
    0b11000000, // 0 : F, E, D, C, B, A allumés
    0b11111001, // 1 : C, B allumés
    0b10100100, // 2 : G, E, D, B, A allumés
    0b10110000, // 3 : G, D, C, B, A allumés
    0b10011001, // 4 : G, F, C, B allumés
    0b10010010, // 5 : G, F, D, C, A allumés
    0b10000010, // 6 : G, F, E, D, C, A allumés
    0b11111000, // 7 : C, B, A allumés
    0b10000000, // 8 : Tous allumés
    0b10010000, // 9 : G, F, D, C, B, A allumés
};

/**
 * @brief Lit l'état des 16 switches et affiche leur valeur en hexadécimal sur les 4 segments.
 */
void sw2seg() {
    u32 switch_value;
    u8 digit_anode_mask;
    int i;

    while (1) {
        
        switch_value = XGpio_DiscreteRead(&Switches_Gpio, SWITCHES_CHANNEL);

        // AN0 est le digit de poids faible (LSB), affichant le quartet 0
        // AN3 est le digit de poids fort (MSB), affichant le quartet 3

        for (i = 0; i < 4; i++) {

            u8 hex_digit = (switch_value >> (i * 4)) & 0xF;
            XGpio_DiscreteWrite(&Seg_Gpio, SEG_CHANNEL, HEX_SEG_TABLE[hex_digit]);

            digit_anode_mask = ~(1 << i) & 0xF;
            XGpio_DiscreteWrite(&Anode_Gpio, ANODE_CHANNEL, digit_anode_mask);

            usleep(DIGIT_TIME_US);
        }
    }
}

int main(void)
{
    print("===== Starting Execution =====");

    XGpio_Initialize(&Seg_Gpio, XPAR_AXI_GPIO_1_BASEADDR);
    XGpio_SetDataDirection(&Seg_Gpio, SEG_CHANNEL, 0x0000);

    XGpio_Initialize(&Anode_Gpio, XPAR_AXI_GPIO_0_BASEADDR);
    XGpio_SetDataDirection(&Anode_Gpio, ANODE_CHANNEL, 0x0000);

    XGpio_Initialize(&Switches_Gpio, XPAR_AXI_GPIO_2_BASEADDR);
    XGpio_SetDataDirection(&Switches_Gpio, SWITCHES_CHANNEL, 0xFFFF);

    sw2seg();

    return 0;
}