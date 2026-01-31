#include <stdio.h>
#include <stdlib.h>
#include <BOARD.h>
#include <Pwm.h>
#include <CAPTOUCH.h>

int main(void){
    //initializing board
    BOARD_Init();
    CAPTOUCH_Init();
    PWM_Init();

    while(1){
        char touched = (int)CAPTOUCH_IsTouched(); //cap is touched will return either 1 or 0
        if(touched >= 1){//if greater than or rqual to 1 it is touched
            printf("touched\r\n");
        }
        else{ //else not touched
            printf("not touched\r\n");
        }
    }
}