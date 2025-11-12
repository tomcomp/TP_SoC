#include <stdio.h>

#include "xgpio.h"
#include "sleep.h"

#include "platform.h"
#include "xil_printf.h"

XGpio Seg_Gpio;
XGpio Anode_Gpio;
XGpio Switches_Gpio;

#define SEG_CHANNEL 1
#define ANODE_CHANNEL 2
#define SWITCHES_CHANNEL 1

#define REFRESH_PERIOD_US 1000 
#define DIGIT_TIME_US (REFRESH_PERIOD_US / 4)

#define MESSAGE_LENGTH 10
#define DISPLAY_TIME_US 500000

// --- Table de Codage des Segments (Cathodes) ---
/*
 * La valeur est une constante de 8 bits pour allumer
 * le segment correspondant au chiffre hexadécimal 
 * Anode Commune : Mettre le bit du segment à '0' pour l'allumer.
*/

const u8 SEG_TABLE[9] = {
    //   0b0GFEDCBA
    0b10001001, // H : G, F, E, C, B allumés
    0b10000110, // E : G, F, E, D, A allumés
    0b11000111, // L : F, E, D allumés
    0b11000000, // O : F, E, D, C, B, A allumés
    0b11111111, // ' '
    0b10100100, // 2 : G, E, D, B, A allumés
    0b11000000, // 0 : F, E, D, C, B, A allumés
    0b10010010, // 5 : G, F, D, C, A allumés
};

const u8 MESSAGE_CODES[MESSAGE_LENGTH] = {
    1,2,3,3,4,5,6,7,6,8
//  H E L L O _ 2 0 2 5
};


int dir_animation = 1;


void hello2seg() {
    
    XGpio_DiscreteWrite(&Anode_Gpio, ANODE_CHANNEL, 0x0);

    xil_printf("Test de validation des codes segments...\n\r");

    for (int i = 0; i < MESSAGE_LENGTH ; i++) {
        u8 seg_code = SEG_TABLE[MESSAGE_CODES[i]];

        XGpio_DiscreteWrite(&Seg_Gpio, SEG_CHANNEL, seg_code);

        usleep(DISPLAY_TIME_US);
    }

    XGpio_DiscreteWrite(&Seg_Gpio, SEG_CHANNEL, 0xFF);
    XGpio_DiscreteWrite(&Anode_Gpio, ANODE_CHANNEL, 0xF);
}

void afficher_hello(int position){
    for (int i = 0; i < 4; i++) {
        int char_index = position + (3-i);
        
    }
}

int main(void){



    XGpio_Initialize(&Seg_Gpio, 1);
    XGpio_SetDataDirection(&Seg_Gpio, SEG_CHANNEL, 0x0000);

    XGpio_Initialize(&Anode_Gpio, 0);
    XGpio_SetDataDirection(&Anode_Gpio, ANODE_CHANNEL, 0x0000);

    XGpio_Initialize(&Switches_Gpio, 2);
    XGpio_SetDataDirection(&Switches_Gpio, SWITCHES_CHANNEL, 0xFFFF);

    sw2seg();

    return 0;
}