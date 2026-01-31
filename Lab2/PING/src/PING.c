#include <stdio.h>
#include <stdlib.h>
#include <PING.h>
#include <Timers.h>

char PING_Init(void) {
    // init other libraries
    BOARD_Init();
    Timers_Init();

    // this block initializes the GPIO output pin (PB8, PWM_5 on shield)
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_8;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // this block inits the timer generated interrupt
    TIM_ClockConfigTypeDef sClockSourceConfig = {0};
    TIM_MasterConfigTypeDef sMasterConfig = {0};
    htim3.Instance = TIM3;
    htim3.Init.Prescaler = 83; // divide by 1 prescaler (84-1) = 1 Mhz tick
    htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim3.Init.Period = 0xFFFF; // MUST CHANGE. number of clock cycles between interrupts
    htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
    {
        return ERROR;
    }
    sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
    if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
    {
        return ERROR;
    }
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
    {
        return ERROR;
    }
    HAL_TIM_Base_Start_IT(&htim3); // start interrupt

    // this block inits the external pin-generted interrupt on any change of pin PB5 (ENC_B)
    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

    return SUCCESS;
}

static uint32_t distance, start_time, end_time, difference; //static used here so the functions can all change the variable

// external interrupt ISR for pin PB5 
void EXTI9_5_IRQHandler(void) {
    // EXTI line interrupt detected 
    if(__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_5) != RESET) {
        __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_5); // clear interrupt flag
        // anything that needs to happen when PB5 (ENC_B) changes state



        int echo = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5); //this reads what is currently in the pin 32 that echo is plugged into
        if(echo == 1){ //this will start once echo starts sending out a signal
            start_time = Timers_GetMicroSeconds(); //captures the start time of when echo sends out the signal
        }
        else{ //when echo returns
            end_time = Timers_GetMicroSeconds(); //captures the end time of when the signals return
            difference = end_time - start_time; //the difference in time, which is how long the signal went on before obstructed
            //formula for distance is d=0.5*v*t
            // distance = (difference * 343) / 2000;//formula for distance using time

            // distance = 0.5 * (difference * 0.000001) * (343 * 1000) * 10; //mm
            distance = 0.5 * (difference * 0.000001) * (343 * 1000); //cm
        }
    }
}

static uint8_t state = 0;
// TIM3 ISR
void TIM3_IRQHandler(void) {
    if (__HAL_TIM_GET_IT_SOURCE(&htim3, TIM_IT_UPDATE) != RESET) {
        __HAL_TIM_CLEAR_IT(&htim3, TIM_IT_UPDATE); // clear interrupt flag
        // state machine of your design
        switch(state){ //switch between two states, 0 state for when we trigger and wait, then 1 state for waiting
            case 0: //state 1
                HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_SET); //writes the trig pin to a high
                __HAL_TIM_SET_AUTORELOAD(&htim3, 10); //waits 10 microseconds
                //this is used with the built in function so that there is no blocking in this code and other functions can run while it is waiting
                __HAL_TIM_SET_COUNTER(&htim3, 0);

                state = 1; //switches state once the waiting is over
                break;
            case 1:
                HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_RESET); //writes the trig pin to a low ending the pulse that activates echo
                __HAL_TIM_SET_AUTORELOAD(&htim3, 60000); //waits 60ms
                //same as before this is nonblocking so throughout that 60ms other things can happen
                __HAL_TIM_SET_COUNTER(&htim3, 0);

                state = 0; //once it is over, it'll restart the state machine going back to state 0
                break;
        }
        
    }
}

unsigned int PING_GetDistance(void) {
    return distance; //returns distance
}

unsigned int PING_GetTimeofFlight(void){
    return difference; //returns the amount of time it took for a signal to leave echo and then come back
}