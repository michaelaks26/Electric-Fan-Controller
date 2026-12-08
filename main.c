//Group 2 :
//Althaf Shafa Hafizha (2606778013)
//Michael Arvel Kristian Susilo (2606897753)
//Hadid Al Rasyid (2606819713)
//Alexandra Aurora Putri Hendry (2606777976)

#include <stdio.h>
// Configuration and Safety Constants
#define MAX_NAME_LEN 32
#define MAX_HISTORY 100
#define MIN_TIMER_SEC 1
#define MAX_TIMER_SEC 7200       //Maximum allowed timer: 2 hours
#define OVERHEAT_LIMIT_SEC 10

// Enum for Main Appliance Modes
typedef enum {
    MODE_OFF = 0,
    MODE_SPINNING,
    MODE_OSCILLATING,
    MODE_SAFETY_STOP
} FanMode;

// Enum for Safety Conditions  
typedef enum {
    SAFETY_OK = 0,
    SAFETY_MOTOR_OVERHEAT,
    SAFETY_TIMER_OUT_OF_RANGE
} SafetyStatus;

// Mode and Safety String Tables
const char MODE_NAMES[][20] = {
    "Off",
    "Spinning",
    "Oscillating",
    "Safety Stop"
};

const char SAFETY_NAMES[][25] = {
    "Normal (Safe)",
    "Motor Overheated",
    "Timer Out of Range"
};

// Struct for Electric Fan State 
typedef struct {
    char name[MAX_NAME_LEN];     // Appliance name 
    float power_watts;           // Current power consumption in watts 
    FanMode mode;                // Current operating mode
    int speed;                   // Speed setting: 0, or 1 to 3 
    int is_oscillating;          // Oscillation flag: 0 = OFF, 1 = ON 
    int natural_mode;            // Natural breeze flag: 0 = OFF, 1 = ON 
    int remaining_time;          // Countdown timer in seconds
    int session_seconds;         // Elapsed seconds in the current run 
    int high_speed_seconds;      // Consecutive seconds at Speed 3 (to check for overheating)
    SafetyStatus safety;         // Current safety status
} ElectricFan;

// Struct for Single Usage History Entry 
typedef struct {
    char mode_name[20];          
    int speed;                   // Speed setting during session 
    int natural_mode;            // Natural mode setting during session 
    int duration;                // Total duration of session in seconds 
} UsageRecord;

// Bounded Array of Structs
UsageRecord history[MAX_HISTORY];
int history_count = 0;           // Tracks recorded entries 



int main(void){
	printf("Electric fan simulator\n");
	
	return 0;
}
