/* 
 * @file    QEI.h
 * @brief   Quadrature Encoder sensing module
 * @author  Adam Korycki
 * @date    November 9, 2023
 * @detail  This module uses the external interrupt module to interface to a quadrature encoder. 
 *          The peripheral is configured to generate interrupts on any change in input of pins PB4
 *          and PB5 (ENC_A and ENC_B on the IO shield).
 *
 *          To alleviate setup headaches the code for setting up the peripheral and the interrupt is below.
 *
 *          char QEI_Init(void) {
 *               //Configure GPIO pins : PB4 PB5 
 *               GPIO_InitTypeDef GPIO_InitStruct = {0};
 *               GPIO_InitStruct.Pin = GPIO_PIN_4|GPIO_PIN_5;
 *               GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
 *               GPIO_InitStruct.Pull = GPIO_NOPULL;
 *               HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
 *
 *               // EXTI interrupt init
 *               HAL_NVIC_SetPriority(EXTI4_IRQn, 0, 0);
 *               HAL_NVIC_EnableIRQ(EXTI4_IRQn);
 *               HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
 *               HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);
 * 
 *               // the rest of the function goes here
 *          }
 * 
 *          // external interrupt ISR for pin PB4 
 *          void EXTI4_IRQHandler(void) {
 *              // EXTI line interrupt detected 
 *              if(__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_4) != RESET) {
 * 
 *                  // anything that needs to happen when PB4 (ENC_A) changes state
 * 
 *                  __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_4); // clear interrupt flag
 *              }
 *          }
 * 
 *          // external interrupt ISR for pin PB5 
 *          void EXTI9_5_IRQHandler(void) {
 *              // EXTI line interrupt detected 
 *              if(__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_5) != RESET) {
 * 
 *                  // anything that needs to happen when PB5 (ENC_B) changes state
 * 
 *                  __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_5); // clear interrupt flag
 *              }
 *          }
 */

#ifndef QEI_H
#define	QEI_H

/*******************************************************************************
 * INCLUDES                                                                    *
 ******************************************************************************/
#include <Board.h>
#include <stdint.h>
#include "stm32f4xx_hal.h"
#include <stm32f4xx_hal_tim.h>
 
/**
 * @function QEI_Init(void)
 * @param none
 * @brief  Enables the Change Notify peripheral and sets up the interrupt, anything
 *         else that needs to be done to initialize the module. 
 * @return SUCCESS or ERROR (as defined in BOARD.h)
*/
char QEI_Init(void);

/**
 * @function QEI_GetPosition(void) 
 * @param none
 * @brief This function returns the current count of the Quadrature Encoder in ticks.      
*/
int QEI_GetPosition(void);

/**
 * @Function QEI_ResetPosition(void) 
 * @param  none
 * @return none
 * @brief  Resets the encoder such that it starts counting from 0.
*/
void QEI_ResetPosition(); 

#endif	/* QEI_H */

