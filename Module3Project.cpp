#include "mbed.h"

#define BUTTON_1 p5
#define BUTTON_2 p6
#define BUTTON_3 p7
#define BUTTON_4 p8

#define RED_LED p9
#define YELLOW_LED p10
#define BLUE_LED p11
#define WHITE_LED p12


// Define the Input pins
	DigitalIn start(BUTTON_1);
	DigitalIn stop(BUTTON_2);
    DigitalIn guard(BUTTON_3);
    DigitalIn temp(BUTTON_4);
	
//Define the Output (pins
    DigitalOut ready(WHITE_LED);
    DigitalOut running(BLUE_LED);
    DigitalOut guarderr(YELLOW_LED);
    DigitalOut temperr(RED_LED);

// Define States for state machine
enum State {IDLE, RUNNING, ERROR};

int Idle ();
int Run();
int Err();
bool CheckErr();


int main()
{
    enum State state = ERROR;

    //initialize lights
        ready    = false;
        running  = false;
        guarderr = false;
        temperr  = false;

    while(1) {
        switch (state){
            case IDLE:
                state = Idle ();
                break;
            case RUNNING:
                state = Run();
                break;
            case ERROR:
                state = Err();
                break;
            default:
                state = ERROR;
        }
       
        wait(0.25);
    }
}

int Idle ()
{
    bool error = CheckErr();

    if(!error && !start){
        return IDLE;
    } else if (error){
        return ERROR;
    } else if (start){
        running = true;
        return RUNNING;
    }
}

int Run()
{
    bool error = CheckErr();

    if(!error && !stop){
        return RUNNING;
    } else if (error){
        return ERROR;
    } else if (stop){
        running = false;
        return IDLE;
    }
}

int Err()
{
    if(CheckErr()){
        return ERROR;
    } else{
        ready = true;
        return IDLE;
    }
}

bool CheckErr()
{
    bool isErr = false;

    if (guard){
        isErr = true;
        guarderr = true;
        running = false;
        ready = false;
        wait(.5);
        guarderr = false;
    }else if (temp){
        isErr = true;
        temperr = true;
        running = false;
        ready = false;
        wait(.5);
        temperr = false;
    }
    return isErr;
}