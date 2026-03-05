#include "mbed.h"

#define BUTTON_1 p5
#define BUTTON_2 p6 
#define BUTTON_3 p7 
#define BUTTON_4 p8 

#define RED_LED p9
#define YELLOW_LED p10
#define BLUE_LED p11

//Define outputs

	DigitalOut led1(RED_LED);
	DigitalOut led2(YELLOW_LED);
	DigitalOut led3(BLUE_LED);
	


//Define interrupt inputs

	InterruptIn b1(BUTTON_1);
	InterruptIn b2(BUTTON_2);
	InterruptIn b3(BUTTON_3);
	InterruptIn b4(BUTTON_4);

//Define counters

    int count1;
    int count2;
    int count3;
    int countMax;

void updateLEDs(){
    //Light the LED corrisponding to the button with the most presses
    if(countMax == count1)
        led1 = 1;
    else
        led1 = 0;
        
    if(countMax == count2)
        led2 = 1;
    else
        led2 = 0;
        
    if(countMax == count3)
        led3 = 1;
    else
        led3 = 0;
    
}


//Define ISRs for the interrupts
void button_1_handler(){
	
	count1++;
	if (count1 > countMax)
	    countMax = count1;
	   
	updateLEDs();
	
}

void button_2_handler(){
	
	// increment the correct counter 
	//and check if it is the new maximum 
	//then update all of the LEDs
	count2++;
	if (count2 > countMax)
	    countMax = count2;
	   
	updateLEDs();
	
}

void button_3_handler(){
	
	count3++;
	if (count3 > countMax)
	    countMax = count3;
	   
	updateLEDs();
	
}

void button_4_handler(){
	
	//initialize everything to 0
	led1 = 0;
	led2 = 0;
	led3 = 0;
	
	count1 = 0;
	count2 = 0;
	count3 = 0;
	countMax = 0;
	
}

/*----------------------------------------------------------------------------
 MAIN function
 *----------------------------------------------------------------------------*/

int main(){
		
	//Initially turn off all LEDs and set all the counters to 0
	
	button_4_handler();


	//Interrupt handlers
	
	b1.rise(&button_1_handler);
	b2.rise(&button_2_handler);
	b3.rise(&button_3_handler);
	b4.rise(&button_4_handler);

	//wait 100 ms
	while(1)
		wait_ms(100);
}
