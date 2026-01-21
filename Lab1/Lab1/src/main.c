#include <stdio.h>
#include <stdlib.h>
#include <Board.h>
#include <ADC.h>
#include <pwm.h>
#include <buttons.h>

uint16_t flex_value; //flex value from ADC_1
uint16_t piezo_value; //piezo value from ADC_0

#define SAMPLE_SIZE 32 //sample size for moving average filter, larger size is smoother filter but less spikes don't really get caught up

//delay function using asm(nop)
void delay_ms(int delay) {
    //variable delay can be tuned to see how long you want to be delayed
    for (int i = 0; i < delay; i++){
        asm("nop");
        if(ADC_Read(ADC_1) > 400){ //if the piezo value spikes again then the nops will go back to 0
            i = 0;
        }
    }
}

int main(void) {
    //initializing the board, adc, and pwm
    BOARD_Init();
    ADC_Init();
    PWM_Init();

    PWM first_pin = PWM_0; 
    PWM_AddPin(first_pin);

    //variables for moving average filter (used from lab 0)
    uint16_t sample_space[SAMPLE_SIZE]; //the amount of samples being taken, bigger is smooth
    uint32_t sum = 0;
    uint8_t  i = 0; //index for going through the samples and seeing when it is full or not
    uint8_t  update = 0; //when to update the moving average because the sample space is full

    while (TRUE) {
        flex_value = ADC_Read(ADC_0); //flex value is being read from pin 36
        piezo_value = ADC_Read(ADC_1); //piezo value is being read from pin 37

        //predicted angle found using the line of best fit from plotting corresponding angles and points onto google sheets (more information in lab report)
        uint16_t predicted_angle = 0.08068572925 * flex_value - 43.25561973;
        predicted_angle = predicted_angle * 20; //multiuplying out the angle HERE to a fitting frequency because if not then it will sound less smooth due to jumps in frequency
        // printf("Predicted Angle: %u degrees\r\n", predicted_angle);

        // Moving average filter//moving average filter (used from lab 0)
        if (update) { //makes sure that when the sample space is full (so like 32) we delete the first one so the sample space is always moving
            sum -= sample_space[i];
        }

        sample_space[i] = predicted_angle; //puts the pot value into the sample space (would start at sample_space[0])
        sum += predicted_angle; //totals the pot values being used

        i++;
        if (i >= SAMPLE_SIZE) { //we have surpassed sample_size, therefore we will reset i and redo the avaerage
            i = 0;
            update = 1;
        }

        uint16_t moving_average; //average moving

        moving_average = (uint16_t)(sum / SAMPLE_SIZE);
        


        PWM_SetFrequency(moving_average);


        if (piezo_value > 400){ //when piezo spike reaches 400 (when tapped). it can be tuned lower to be more sensitive to taps or higher to not be
            // printf("BOOOOOOOOOOOOMMMMMMM\r\n");
            PWM_SetDutyCycle(first_pin, 50); //turn on the speaker
            delay_ms(20000); //delay which can be longer if larger number
        }
        else{
            PWM_SetDutyCycle(first_pin, 0); //turn off speaker
        }
        


        
        // PWM_SetDutyCycle(first_pin, 50);
        printf("Flex: %u, predicted angle: %u, moving average: %u | piezo value: %u\r\n", flex_value, predicted_angle, moving_average, piezo_value);
    }
}