#include <stdio.h>
#include <stdlib.h>
#include <BOARD.h>
#include <Pwm.h>
#include <QEI.h>

int main(void)
{

    ///initializing board, QEI, and PWM
    BOARD_Init();
    QEI_Init();
    PWM_Init();

    //renaming each PIN for ease
    PWM red = PWM_0;
    PWM green = PWM_1;
    PWM blue = PWM_2;
    PWM_AddPin(red); //R
    PWM_AddPin(green); //G
    PWM_AddPin(blue); //B

    //these are the values of rgb that will be changed 
    int r = 0;
    int g = 100;
    int b = 100;

    //temp is kept track of which will be used to add or subtrack values
    int temp;

    while(1){
        //this will get the position and keep it
        int position = QEI_GetPosition();

        //this if statement ensures the position will wrap around to 0once it goes up to 360 or -360
        if(position > 360 || position < -360){
            QEI_ResetPosition();
        }

        //this will reset the color to blue when the knob position is at the top
        if(position == 360 || position == 0){
            g = 100;
            r = 100;
            b = 0;
        }

        //positions are kept in increments of 120 which is 360/3
        else if(0 < position && position < 120){
            //this formula was derived to porportionally have the position out of 360 equal to the color value out of 100
            temp = 100 * (position)/120;
            b = temp; //blue is temp because it is the one about to disappear
            g = 100 - temp; //green is 100-temp because it is sppearing
            r = 100; //red doesn't appear in this section
        }
        else if(position == 120){ //at this third, green is the main color
            r = 100;
            b = 100;
            g = 0;
        }
        else if(120 < position && position < 240){
            temp = 100 * (position - 120)/120; //position -120 because now position is above 120, which makes the color value greater than 100
            g = temp; //green is the one disappearing
            r = 100 - temp; //red is appearing
            b = 100; //blue is never here
        }
        //same comments apply below for each third and the negative values
        else if(position == 240){
            g = 100;
            b = 100;
            r = 0;
        }
        else if(240 < position && position < 360){
            temp = 100 * (position - 240)/120;
            b = 100 - temp;
            r = temp;
            g = 100;
        }
        //backwards
        else if(-120 < position && position < 0){
            temp = 100 * (abs(position))/120;
            b = temp;
            r = 100 - temp;
            g = 100;
        }
        else if(position == -120){
            g = 100;
            b = 100;
            r = 0;
        }
        else if(-240 < position && position < -120){
            temp = 100 * (abs(position) - 120)/120;
            r = temp;
            g = 100 - temp;
            b = 100;
        }
        else if(position == -240){
            r = 100;
            b = 100;
            g = 0;
        }
        else if(-360 < position && position < -240){
            temp = 100 * (abs(position) - 240)/120;
            g = temp;
            b = 100 - temp;
            r = 100;
        }

        //setting duty cycle will set the colors
        PWM_SetDutyCycle(blue, b);
        PWM_SetDutyCycle(red, r);
        PWM_SetDutyCycle(green, g);
        printf("Position: %d, r: %d, g: %d, b: %d\r\n", position, r, g, b);
    }
}