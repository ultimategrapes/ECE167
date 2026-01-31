#include <stdio.h>
#include <stdlib.h>
#include <QEI.h>

#define STEP 5

void QEI_IRQ();

void QEI_Init(void) {
    //Configure GPIO pins : PB4 PB5 
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_4|GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // EXTI interrupt init
    HAL_NVIC_SetPriority(EXTI4_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(EXTI4_IRQn);
    HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

    // the rest of the function goes here
}

// external interrupt ISR for pin PB5 (THIS IS ENC_B)
void EXTI9_5_IRQHandler(void) {
    // EXTI line interrupt detected 
    if(__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_5) != RESET) {
        __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_5); // clear interrupt flag
        QEI_IRQ();
    }
}

// external interrupt ISR for pin PB4 (THIS IS ENC_A)
void EXTI4_IRQHandler(void) {
    // EXTI line interrupt detected 
    if(__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_4) != RESET) {
        __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_4); // clear interrupt flag
        QEI_IRQ();
    }
}

//initializing variables
static int position = 0; //static because it is going to be constant and changing only when I change it
int prev_A = 0;
int prev_B = 0;

void QEI_IRQ() {
    //state machine of your design

    //current values are kept track of
    int current_A;
    int current_B;

    //this returns what the current values of A and B are and will change as the knob changes
    if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_4)){
        current_A = 1;
    } else {
        current_A = 0;
    } 
    if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5)){
        current_B = 1;
    } else {
        current_B = 0;
    }
    // printf("A: %d B: %d\n", current_A, current_B);
    // if(current_A == prev_A && current_B == prev_B){
    //     printf("no movement\r\n");
    // }
    //this keeps track of what state we were in and what we are in
    //so the first 2 are (A,B) previous and the second two in the if statement are (A,B) current
    //STEP is added or subtracted according to define step in order to manipulate how fast the knob is able to change values
    if(prev_A == 0 && prev_B == 0 && current_A == 0 && current_B == 1){
        // printf("prev_A: %d, prev_B: %d, current_A: %d, current_B: %d\r\n", prev_A, prev_B, current_A, current_B);
        position = position - STEP;
    }
    else if(prev_A == 0 && prev_B == 1 && current_A == 1 && current_B == 1){
        // printf("prev_A: %d, prev_B: %d, current_A: %d, current_B: %d\r\n", prev_A, prev_B, current_A, current_B);
        position = position - STEP;
    }
    else if(prev_A == 1 && prev_B == 1 && current_A == 1 &&current_B == 0){
        // printf("prev_A: %d, prev_B: %d, current_A: %d, current_B: %d\r\n", prev_A, prev_B, current_A, current_B);
        position = position - STEP;
    }
    else if(prev_A == 1 && prev_B == 0 && current_A == 0 && current_B == 0){
        // printf("prev_A: %d, prev_B: %d, current_A: %d, current_B: %d\r\n", prev_A, prev_B, current_A, current_B);
        position = position - STEP;
    }
    //switching direction
    else if(prev_A == 0 && prev_B == 0 && current_A == 1 && current_B == 0){
        // printf("prev_A: %d, prev_B: %d, current_A: %d, current_B: %d\r\n", prev_A, prev_B, current_A, current_B);
        position = position + STEP;
    }
    else if(prev_A == 1 && prev_B == 0 && current_A == 1 && current_B == 1){
        // printf("prev_A: %d, prev_B: %d, current_A: %d, current_B: %d\r\n", prev_A, prev_B, current_A, current_B);
        position = position + STEP;
    }
    else if(prev_A == 1 && prev_B == 1 && current_A == 0 && current_B == 1){
        // printf("prev_A: %d, prev_B: %d, current_A: %d, current_B: %d\r\n", prev_A, prev_B, current_A, current_B);
        position = position + STEP;
    }
    else if(prev_A == 0 && prev_B == 1 && current_A == 0 && current_B == 0){
        // printf("prev_A: %d, prev_B: %d, current_A: %d, current_B: %d\r\n", prev_A, prev_B, current_A, current_B);
        position = position + STEP;
    }
    //setting new previous values
    prev_A = current_A;
    prev_B = current_B;
}

//these functions will return global position variable or set it to 0
int QEI_GetPosition(void){
    return position;
}

void QEI_ResetPosition(){
    position = 0;
}