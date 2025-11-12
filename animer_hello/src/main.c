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
#define DIGIT_TIME_US (REFRESH_PERIOD_US / 4)

#define MESSAGE_LENGTH 10
#define DISPLAY_TIME_US 500000
#define ANIMATION_DELAY_MS 300

// --- Table de Codage des Segments (Cathodes) ---
/*
 * La valeur est une constante de 8 bits pour allumer
 * le segment correspondant au chiffre hexadécimal 
 * Anode Commune : Mettre le bit du segment à '0' pour l'allumer.
*/

const u8 SEG_TABLE[8] = {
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
    0,1,2,2,3,4,5,6,5,7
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

/**
 * @brief Affiche 4 caractères du message sur les 4 afficheurs.
 */
void afficher_hello(int position) {
    for (int i = 0; i < 4; i++) {        
        int char_index = position + (i);
        u8 segment_code;
        
        if (char_index >= 0 && char_index < MESSAGE_LENGTH) {
            segment_code = SEG_TABLE[MESSAGE_CODES[char_index]];
        } else {
            segment_code = SEG_TABLE[4]; // Indice 14 = Espace (0xFF)
        }
        
        XGpio_DiscreteWrite(&Seg_Gpio, SEG_CHANNEL, segment_code);
    
        u8 digit_anode_mask = ~(1 << (3 - i)) & 0xF; 
        
        XGpio_DiscreteWrite(&Anode_Gpio, ANODE_CHANNEL, digit_anode_mask);

        usleep(DIGIT_TIME_US); 
    }
}

/**
 * @brief Anime le message "HELLO 2025" selon le sens spécifié.
 * Le défilement est continu (boucle infinie).
 *
 * @param sens Sens de l'animation: 1 (Droite->Gauche, décalage vers la gauche), 
 * -1 (Gauche->Droite, décalage vers la droite).
 */
void Animer_message() {
    int position;
    int max_position;
    int min_position;

    min_position = -(4);
    max_position = MESSAGE_LENGTH; 

    while (1) {
        for (position = min_position; position <= max_position; position++) {
            for(int i = 0; i < (ANIMATION_DELAY_MS * 1000) / REFRESH_PERIOD_US; i++) {
                afficher_hello(position);
            }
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

    Animer_message();
    

    return 0;
}