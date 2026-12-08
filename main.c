//Group 2 :
//Althaf Shafa Hafizha (2606778013)
//Michael Arvel Kristian Susilo (2606897753)
//Hadid Al Rasyid (2606819713)
//Alexandra Aurora Putri Hendry (2606777976)

#include <stdio.h>
#include <string.h>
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

// Function Prototypes

void initFan(ElectricFan *fan, const char appliance_name[]);

void displayStatus(const ElectricFan *fan,
                   const char mode_names[][20],
                   const char safety_names[][25]);

void setPower(ElectricFan *fan, int turn_on,
              UsageRecord history[], int *history_count,
              const char mode_names[][20]);

void setSpeed(ElectricFan *fan, int speed);

void setOscillation(ElectricFan *fan, int enable);

void setNaturalMode(ElectricFan *fan, int enable);

void setTimer(ElectricFan *fan, int seconds);

void runOneSecond(ElectricFan *fan, UsageRecord history[], int *history_count,
                  const char mode_names[][20]);

void stopOperation(ElectricFan *fan, UsageRecord history[], int *history_count,
                   const char mode_names[][20]);

void resetSafety(ElectricFan *fan);

void displayUsageHistory(const UsageRecord history[], int history_count);

void displayStatistics(const UsageRecord history[], int history_count, float power_watts);


int main(void){
	ElectricFan fan;
	int choice;
	char input[50];
	int value;
	
	initFan(&fan, "Electric fan");
	
	while (1){
	
	displayStatus(&fan, MODE_NAMES, SAFETY_NAMES);
	
	printf("ELECTRIC FAN MENU\n");
    printf("1. Power ON\n");
    printf("2. Power OFF\n");
    printf("3. Set Speed\n");
    printf("4. Set Oscillation\n");
    printf("5. Set Natural Mode\n");
    printf("6. Set Timer\n");
    printf("7. Stop Operation\n");
    printf("8. Run One Second\n");
    printf("9. Reset Safety\n");
    printf("10. View Usage History\n");
    printf("11. View Statistics\n");
    printf("12. Display Status\n");
    printf("13. Exit\n");
    
    printf("Please enter your choice: ");
    
    if (fgets(input, sizeof(input), stdin) == NULL)
    break;

	if (input[0] == '\n')
    choice = 8;
	else if (sscanf(input, "%d", &choice) != 1)
    choice = -1;

        switch (choice) {
            case 1:
            	//setPower(&fan, 1, history, &history_count, MODE_NAMES);
                printf("Power ON selected\n");
                break;

            case 2:
            	//setPower(&fan, 0, history, &history_count, MODE_NAMES);
                printf("Power OFF selected\n");
                break;

            case 3:
                printf("Set Speed selected\n");
                	printf("Enter speed (1-3): ");
    				if (fgets(input, sizeof(input), stdin) != NULL &&
        				sscanf(input, "%d", &value) == 1) {
        			//	setSpeed(&fan, value);
       					printf("Speed selected: %d\n", value);
    				} else {
        				printf("Invalid input!\n");
    				}
                	break;

            case 4:
                printf("Set Oscillation selected\n");
    			printf("Oscillation (0 = OFF, 1 = ON): ");
   				if (fgets(input, sizeof(input), stdin) != NULL &&
        			sscanf(input, "%d", &value) == 1) {
        			printf("Oscillation selected: %d\n", value);
    			} else {
        			printf("Invalid input!\n");
    			}
                break;

            case 5:
                printf("Set Natural Mode selected\n");
                printf("Natural Mode (Enter 0 for OFF, 1 for ON): ");
   				if (fgets(input, sizeof(input), stdin) != NULL &&
        			sscanf(input, "%d", &value) == 1) {
        			printf("Natural Mode selected: %d\n", value);
    			} else {
        			printf("Invalid input!\n");
    			}
                break;

            case 6:
                printf("Set Timer selected\n");
                printf("Enter timer (1-7200 seconds): ");
    			if (fgets(input, sizeof(input), stdin) != NULL &&
        			sscanf(input, "%d", &value) == 1) {
        			printf("Timer selected: %d seconds\n", value);
    			} else {
        			printf("Invalid input!\n");
    			}
                break;

            case 7:
            	//stopOperation(&fan, history, &history_count, MODE_NAMES);
                printf("Stop Operation selected\n");
                break;

            case 8:
            	//unOneSecond(&fan, history, &history_count, MODE_NAMES);
                printf("Run One Second selected\n");
                break;

            case 9:
            	//resetSafety(&fan);
                printf("Reset Safety selected\n");
                break;

            case 10:
            	//displayUsageHistory(history, history_count);
                printf("View Usage History selected\n");
                break;

            case 11:
            	//displayStatistics(history, history_count, fan.power_watts);
                printf("View Statistics selected\n");
                break;

            case 12:
                //displayStatus(&fan, MODE_NAMES, SAFETY_NAMES);
                break;

            case 13:
                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid input!\n");
                break;
            }
        }
	return 0;
}

void initFan(ElectricFan *fan, const char appliance_name[]) {
    strncpy(fan->name, appliance_name, MAX_NAME_LEN - 1);
    fan->name[MAX_NAME_LEN - 1] = '\0';

    fan->power_watts = 0.0;
    fan->mode = MODE_OFF;
    fan->speed = 0;
    fan->is_oscillating = 0;
    fan->natural_mode = 0;
    fan->remaining_time = 0;
    fan->session_seconds = 0;
    fan->high_speed_seconds = 0;
    fan->safety = SAFETY_OK;
}

void displayStatus(const ElectricFan *fan,  const char mode_names[][20],
                   const char safety_names[][25]) {

    printf("FAN STATUS\n");
    printf("Device       : %s\n", fan->name);
    printf("Mode         : %s\n", mode_names[fan->mode]);
    printf("Speed        : %d\n", fan->speed);
    printf("Power        : %.1f W\n", fan->power_watts);
    printf("Oscillation  : %s\n", fan->is_oscillating ? "ON" : "OFF");
    printf("Natural Mode : %s\n", fan->natural_mode ? "ON" : "OFF");
    printf("Timer        : %d seconds\n", fan->remaining_time);
    printf("Session      : %d seconds\n", fan->session_seconds);
    printf("Safety       : %s\n", safety_names[fan->safety]);
}
