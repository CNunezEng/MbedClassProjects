#include "mbed.h"

#define BUTTON_1 p5
#define BUTTON_2 p6
#define BUTTON_3 p7
#define BUTTON_4 p8

#define RED_LED p9
#define YELLOW_LED p10
#define BLUE_LED p11


// Define the Input pins
	DigitalIn bit1(BUTTON_1);
	DigitalIn bit2(BUTTON_2);
	DigitalIn bit3(BUTTON_3);
	DigitalIn bit4(BUTTON_4);

//Define the Output pins
	DigitalOut outred(RED_LED);
	DigitalOut outyellow(YELLOW_LED);
	DigitalOut outblue(BLUE_LED);

//Define Input/Output buses
	BusIn inswitch(BUTTON_4,BUTTON_3,BUTTON_2,BUTTON_1);
	BusOut outled(BLUE_LED, YELLOW_LED, RED_LED);

void ControlLED_DigitalIO ();
void ControlLED_BusIO ();


int main()
{
    while(1) {
        //ControlLED_DigitalIO ();
         ControlLED_BusIO ();
        wait(0.25);
    }
}

void ControlLED_DigitalIO (){
          int max = bit1 && bit2 && bit3 && bit4;
          outred = (!bit1 && !bit2)||(!bit1 && bit3)||max;
          outyellow = bit1 ^ bit2 || max;
          outblue = bit1;
}

void ControlLED_BusIO (){
    
    switch(inswitch)
    {
        case 0 ... 3 :
            outled = 0b100;
            break;
        case 4 ... 5:
            outled = 0b010;
            break;
        case 6 ... 7:
            outled = 0b110;
            break;
        case 8 ... 11:
            outled = 0b011;
            break;
        case 12 ... 14:
            outled = 0b001;
            break;
        case 15:
            outled = 0b111;
            break;
        default:
            outled = 0b000;
    }
}