#include "mbed.h"

#define BUTTON_1 p5
#define BUTTON_2 p6
#define BUTTON_3 p7
#define BUTTON_4 p8

#define RED_LED p9
#define YELLOW_LED p10
#define BLUE_LED p11
#define WHITE_LED_1 p12
#define WHITE_LED_2 p13

#define MAX_OCCUPENCY 8
#define CUT_TIME 15

// Define outputs

DigitalOut full(RED_LED);
DigitalOut empty(YELLOW_LED);
DigitalOut chair1(WHITE_LED_1);
DigitalOut chair2(WHITE_LED_2);
DigitalOut kidsChair(BLUE_LED);

// Define interrupt inputs

InterruptIn adultEntry(BUTTON_1);
InterruptIn kidEntry(BUTTON_2);
InterruptIn fireAlarm(BUTTON_3);

// Define counters

unsigned int occupiedChairs;
unsigned int kidbarbertime;
unsigned int barber1time;
unsigned int barber2time;
unsigned int numKids;

//
void barber_available()
{
    printf("Current Occupency: %d \n", occupiedChairs);
	// if any hit zero a chair is available
	if ((barber1time == 0) && (occupiedChairs > (numKids * 2)))
	{
		// fill the chair
		printf("barber 1 cut starting\n");
		occupiedChairs--;
		barber1time = CUT_TIME;
		chair1 = true;
	}
	if ((barber2time == 0) && (occupiedChairs > (numKids * 2)))
	{
		// fill the chair
		printf("barber 2 cut starting\n");
		occupiedChairs--;
		barber2time = CUT_TIME;
		chair2 = true;
	}
	if ((kidbarbertime == 0) && (occupiedChairs > 0))
	{
		// fill the chair
		printf("kid barber cut starting\n");
		occupiedChairs--;
		kidbarbertime = CUT_TIME;
		kidsChair = true;
	}

	// turn on the Max occupency light
	if (occupiedChairs >= MAX_OCCUPENCY)
	{
		printf("max hit\n");
		full = true;
	}
	else{
	    full = false;
	}
	if (occupiedChairs > 0)
	{
		empty = false;
	}
}

// this runs to update the state of the barbers shop
void timePassed()
{
	barber_available();
	// update counters

	if (barber1time > 0)
	{
		barber1time--;
	}
	if (barber2time > 0)
	{
		barber2time--;
	}
	if (kidbarbertime > 0)
	{
		kidbarbertime--;
	}

	// check if the cut is over
	if (barber1time == 0)
	{
		printf("barber 1 cut over\n");
		chair1 = false;
	}
	if (barber2time == 0)
	{
		printf("barber 2 cut over\n");
		chair2 = false;
	}
	if (kidbarbertime == 0)
	{
		printf("kidbarber cut over\n");
		kidsChair = false;

		if(numKids > 0)
		{
			numKids--;
			occupiedChairs--;
		}
	}
}

// Define ISRs for the interrupts
void reset_handler()
{
	printf("Reseting\n");
	occupiedChairs = 0;
	kidbarbertime = 0;
	barber1time = 0;
	barber2time = 0;
	numKids = 0;

	full = 0;
	empty = 1;
	chair1 = 0;
	chair2 = 0;
	kidsChair = 0;
}

void adult_entry_handler()
{

	// add the adult to the waiting room
	if (occupiedChairs < MAX_OCCUPENCY)
	{
		occupiedChairs++;
		printf("Adult added\n");
	}

	barber_available();
}

void kid_entry_handler()
{

	// add the kid and helper to waiting area
	if (occupiedChairs < (MAX_OCCUPENCY + 1))
	{
		occupiedChairs = occupiedChairs + 2;
		numKids++;
		printf("kid added\n");
	}

	barber_available();
}

/*----------------------------------------------------------------------------
 MAIN function
 *----------------------------------------------------------------------------*/

int main()
{

	// Initiallize
	printf("initializing\n");
	reset_handler();

	// Interrupt handlers
	fireAlarm.rise(&reset_handler);
	kidEntry.rise(&kid_entry_handler);
	adultEntry.rise(&adult_entry_handler);

	// Interuptable loop
	while (1)
	{
		wait_ms(2000);
		timePassed();
	}
}
