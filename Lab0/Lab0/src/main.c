#include <stdio.h>
#include <stdlib.h>
#include <Board.h>
#include <pwm.h>
#include <ADC.h>
#include <buttons.h>

uint16_t pot_value; //potentiometer value
uint16_t button_value; //button value

int main(void) {

    //initializing the board, ADC, PWM, and button
    BOARD_Init();
    ADC_Init();
    PWM_Init(); 
    BUTTONS_Init();
    PWM first_pin = PWM_0; 
    PWM_AddPin(first_pin);

    uint16_t sample_space[32]; //the amount of samples being taken, bigger is smooth
    uint32_t sum = 0;
    uint8_t  i = 0; //index for going through the samples and seeing when it is full or not
    uint8_t  update = 0; //when to update the moving average because the sample space is full

    while(TRUE){
        // printf("hello world\r\n");
        pot_value = ADC_Read(POT);

        //moving average filter
        if (update) { //makes sure that when the sample space is full (so like 32) we delete the first one so the sample space is always moving
            sum -= sample_space[i];
        }

        sample_space[i] = pot_value; //puts the pot value into the sample space (would start at sample_space[0])
        sum += pot_value; //totals the pot values being used

        i++;
        if (i >= 32) { //we have surpassed sample_size, therefore we will reset i and redo the avaerage
            i = 0;
            update = 1;
        }

        uint16_t moving_average; //average moving

        moving_average = (uint16_t)(sum / 32);

        // printf("pot_value = %u \r\n", pot_value);
        printf("pot_value = %u moving_average = %u\r\n", pot_value, moving_average);

        button_value = buttons_state();
        // printf("button_value = %u \r\n", button_value);
        button_value = ~button_value & 0x0F; //inverting the button state so each individual button can be selected
        // printf("button_value after invert = %u \r\n", button_value);
        if (button_value & 0x08) { //for button 11
            printf("b11\r\n");
            PWM_SetFrequency(1000 + moving_average);
            PWM_SetDutyCycle(first_pin, 10);
        } if (button_value & 0x04) { //for button 12
            printf("b12\r\n");
            PWM_SetFrequency(2000 + moving_average); 
            PWM_SetDutyCycle(first_pin, 10);
        } if (button_value & 0x02) { // for button 13
            printf("b13\r\n");
            PWM_SetFrequency(3000 + moving_average);
            PWM_SetDutyCycle(first_pin, 10);
        } if (button_value & 0x01) { // for button 14
            printf("b14\r\n");
            PWM_SetFrequency(4000 + moving_average);
            PWM_SetDutyCycle(first_pin, 10);
        } if (!button_value) { //no buttons pressed, button value == 0
            PWM_SetDutyCycle(first_pin, 0); //button not down
        }
    }
}
