/*
 * File:   pwm.h
 * Author: Adam Korycki
 *
 * Created on October 5, 2023
 */

#ifndef PWM_H
#define	PWM_H

#include <stdint.h>
#include "stm32f4xx_hal.h"
#include "stm32f411xe.h"
#include "stm32f4xx_hal_tim.h"

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim4;

// pwm channel struct with timer and channel attributes + bit mask for book keeping
struct PWM {
    TIM_HandleTypeDef* timer;
    unsigned int channel;
    unsigned char mask;
}; // User-level PWM channels for inits/updating duty cycle etc...
const struct PWM PWM_0 = {&htim1, TIM_CHANNEL_1, 0x1};
const struct PWM PWM_1 = {&htim1, TIM_CHANNEL_2, 0x2};
const struct PWM PWM_2 = {&htim1, TIM_CHANNEL_3, 0x4};
const struct PWM PWM_3 = {&htim1, TIM_CHANNEL_4, 0x8};
const struct PWM PWM_4 = {&htim4, TIM_CHANNEL_1, 0x10};
const struct PWM PWM_5 = {&htim4, TIM_CHANNEL_3, 0x20};

/**
 * @Function PWM_Init(void)
 * @param None
 * @return SUCCESS or ERROR
 * @brief  Initializes the timer for the PWM system and set to the default frequency of 1 khz
 * @note  None.
 * @author Adam Korycki, 2023.10.05 */
char PWM_Init(void);

/**
 * @Function PWM_SetFrequency(unsigned int NewFrequency)
 * @param NewFrequency - new frequency to set. must be between 100 hz and 100 khz
 * @return SUCCESS OR ERROR
 * @brief  Changes the frequency of the PWM system.
 * @note  Behavior of PWM channels during Frequency change is undocumented
 * @author Adam Korycki, 2023.10.05 */
char PWM_SetFrequency(unsigned int NewFrequency);

/**
 * @Function PWM_GetFrequency(void)
 * @return Frequency of system in Hertz
 * @brief  gets the frequency of the PWM system.
 * @author Adam Korycki, 2023.10.05 */
unsigned int PWM_GetFrequency(void);

/**
 * @Function PWM_AddPin(struct PWM PWM_x)
 * @param PWM_x - PWM channel to enable and configure
 * @return SUCCESS OR ERROR
 * @brief  Adds new pin to the PWM system. If any pin is already active it errors
 * @author Adam Korycki, 2023.10.05 */
char PWM_AddPin(struct PWM PWM_x);

/**
 * Function  PWM_SetDutyCycle
 * @param PWM_x - PWM channel to start and set duty cyle
 * @param Duty - duty cycle for the channel (0-100)
 * @return SUCCESS or ERROR
 * @remark Enables the pwm pin if not already enabled and sets the Duty Cycle for a Single Channel
 * @author Adam Korycki, 2023.10.05  */
char PWM_SetDutyCycle(struct PWM PWM_x, unsigned int Duty);

/**
 * Function  PWM_GetDutyCycle
 * @param Channels, use #defined PWM_PORTxxx
 * @return Duty cycle
 * @remark Gets the Duty Cycle for a Single Channel and returns error if that channel is not enabled
 * @author Adam Korycki, 2023.10.05  */
unsigned int PWM_GetDutyCycle(char Channel);

/**
 * Function: PWM_End
 * @param None
 * @return SUCCESS or ERROR
 * @remark Disables the PWM sub-system and releases all pins.
 * @author Adam Korycki, 2023.10.05  */
char PWM_End(void);


#endif
