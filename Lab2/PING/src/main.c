#include <stdio.h>
#include <stdlib.h>
#include <BOARD.h>
#include <Pwm.h>
#include <PING.h>

#define SAMPLE_SIZE 128 //sample size, larger to smmoth out the values

int main(void){
    BOARD_Init();
    PING_Init();
    PWM_Init();

    //integers stored for distance and time of flight
    uint32_t dist;
    uint32_t tof;


    //variables copied off of lab0 moving average filter
    uint16_t sample_space[SAMPLE_SIZE]; //the amount of samples being taken, bigger is smooth
    uint32_t sum = 0;
    uint8_t  i = 0; //index for going through the samples and seeing when it is full or not
    uint8_t  update = 0; //when to update the moving average because the sample space is full
    PWM_SetDutyCycle(PWM_0, 50);
    // PWM_SetFrequency(1000);

    
    while(1){
        //getting distance and time of flight at all times
        dist = PING_GetDistance();
        tof = PING_GetTimeofFlight();
        
        //formula dervied from least squares regression
        float predicted_dist = .003374622274*dist + 0.05650270863;

        //multiplying the value by 1000 because I captured the values by feet where the largest would be 3.5
        u_int32_t smooth_dist = predicted_dist * 1000;


        // Moving average filter//moving average filter (used from lab 0)
        if (update) { //makes sure that when the sample space is full (so like 32) we delete the first one so the sample space is always moving
            sum -= sample_space[i];
        }
        sample_space[i] = smooth_dist; //puts the pot value into the sample space (would start at sample_space[0])
        sum += smooth_dist; //totals the pot values being used
        i++;
        if (i >= SAMPLE_SIZE) { //we have surpassed sample_size, therefore we will reset i and redo the avaerage
            i = 0;
            update = 1;
        }
        uint16_t moving_average; //average moving
        moving_average = (uint16_t)(sum / SAMPLE_SIZE);


        printf("dist: %u, predicted_dist: %.2f, moving average: %u, tof: %u\r\n",
             dist, predicted_dist, moving_average, tof);

        //adding 500 because otherwise the frequency would be too low
        PWM_SetFrequency(moving_average + 500);
    }
}