#include <stdio.h>
#include <stdlib.h>
#include <CAPTOUCH.h>
#include <Timers.h>

#define SAMPLE_SIZE 16

void CAPTOUCH_Init(void) {
    Timers_Init();
    //Configure GPIO pin PB5 
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
 
    // EXTI interrupt init
    HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);
  
    // the rest of the function goes here
}
  
static uint32_t difference, start_time, end_time;
static uint16_t sample_space[SAMPLE_SIZE]; //the amount of samples being taken, bigger is smooth
static uint32_t sum = 0;
static uint8_t  i = 0; //index for going through the samples and seeing when it is full or not
static uint8_t  update = 0; //when to update the moving average because the sample space is full
static uint16_t average; //average moving

// external interrupt ISR for rising edge of pin PB5  
void EXTI9_5_IRQHandler(void) {
    // EXTI line interrupt detected 
    if(__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_5) != RESET) {
        // Clear interrupt flag.
        __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_5);
        int touched = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5);
        // Anything that needs to happen on rising edge of PB5
        // (ENC_B).
        if(touched == 1){
            start_time = Timers_GetMicroSeconds();
        }
        else{ //when echo returns
            end_time = Timers_GetMicroSeconds(); //captures the end time of when the signals return
            
            // printf("%d\r\n", end_time);
            
            difference = end_time - start_time;
            // printf("%d\r\n", difference);
            // start_time = end_time;
            // printf("%d\r\n", difference);
            // Moving average filter//moving average filter (used from lab 0)
            if (update) { //makes sure that when the sample space is full (so like 32) we delete the first one so the sample space is always moving
                sum -= sample_space[i];
            }
            sample_space[i] = difference; //puts the pot value into the sample space (would start at sample_space[0])
            sum += difference; //totals the pot values being used
            
            i++;
            if (i >= SAMPLE_SIZE) { //we have surpassed sample_size, therefore we will reset i and redo the avaerage
                i = 0;
                update = 1;
            }

            average = (uint16_t)(sum / SAMPLE_SIZE);
            // printf("moving average:%d\r\n", average);
        }
        // printf("moving average:%d\r\n", average);
        //there are so many print statements because i didnt connect the board to ground and i thought it was literally any other problem
    }
}

char CAPTOUCH_IsTouched(void){
    //the average lingers around 116-117 when untouched
    //120 if brushed
    //130 if lightly touched
    //160 if firmly touched
    //and about 200 or above if firmly squeezed
    printf("moving average: %d, ", average);
    if(average >= 120){
        return 1;
    }
    else{
        return 0;
    }
}