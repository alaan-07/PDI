#include "riscv_types.h"
#include "riscv_uart.h"
#include "clinc.h"
#include "dispatch.h"
#include "log.h"

#include "riscv_monotonic_clock.h"

#define NULL (0)

void emu_execution_time( uint32_t mseconds )
{
    delay( ((uint64_t)CLINT_CLOCK / 1000ULL) * mseconds );
}

void TAvoidObstacle(void)
{
	printf(" Start Avoid Obstacles\n");
	print_date_time_from_Y2K(GetUniversalTime_Y2K());
	emu_execution_time(2000);
	printf(" End Avoid Obstacles\n");
	print_date_time_from_Y2K(GetUniversalTime_Y2K());
}

void TPathTracking(void)
{
	printf(" Start Path Tracking\n");
	print_date_time_from_Y2K(GetUniversalTime_Y2K());
	emu_execution_time(3000);
	printf(" End Path Tracking\n");
	print_date_time_from_Y2K(GetUniversalTime_Y2K());
}

void TSensorFusion(void)
{
	printf(" Start Sensor Fusion\n");
	print_date_time_from_Y2K(GetUniversalTime_Y2K());
	emu_execution_time(5000);
	printf(" End Sensor Fusion\n");
	print_date_time_from_Y2K(GetUniversalTime_Y2K());
}

void TCalculatePath(void)
{
	printf(" Start Calculate Path\n");
	print_date_time_from_Y2K(GetUniversalTime_Y2K());
	emu_execution_time(6000);
	printf(" End Calculate Path\n");
	print_date_time_from_Y2K(GetUniversalTime_Y2K());
}

// Definition of the configuration macros
// CLINT_CLOCK is 10000000
#define CYCLIC_EXECUTIVE_PERIOD_IN_SECONDS 10
#define CYCLIC_EXECUTIVE_PERIOD_IN_TICKS (CYCLIC_EXECUTIVE_PERIOD_IN_SECONDS * CLINT_CLOCK)

#define CYCLIC_EXECUTIVE_HYPER_PERIOD 3
#define CYCLIC_EXECUTIVE_TASKS_NUMBER 4

// Two-dimensional function pointer array to define
// the sequence of tasks of the cyclic executive
void (*cyclic_executive [CYCLIC_EXECUTIVE_HYPER_PERIOD]
                        [CYCLIC_EXECUTIVE_TASKS_NUMBER+1])(void) = {
				{TAvoidObstacle, TPathTracking, TSensorFusion, NULL, NULL},
				{TAvoidObstacle, TCalculatePath, NULL, NULL, NULL},
				{TAvoidObstacle, TPathTracking, NULL, NULL, NULL}
};

// Main function
int main()
{
	// Declaration of control variables of the cyclic executive
	uint8_t current_period = 0;
	int task_index = 0;
	uint64_t next_period_in_ticks_from_reset;

	// Init Timing Service
	InitMonotonicClock(date_time_to_Y2K(12, 10, 26, 12, 40, 0));

	// Get Absolute reference
	next_period_in_ticks_from_reset = get_ticks_from_reset();

	while(1) {
		task_index = 0; // set to 0 at the start of each basic period

		printf("\nStart period: %d\n", current_period);
		print_date_time_from_Y2K(GetUniversalTime_Y2K());

		// Control the execution of the tasks of each basic period
		while( cyclic_executive[current_period][task_index] != NULL ) {
			cyclic_executive[current_period][task_index]();
			task_index++;
		}

		// Synchronisation with the start of the next basic period
		next_period_in_ticks_from_reset += CYCLIC_EXECUTIVE_PERIOD_IN_TICKS;
		wait_until(next_period_in_ticks_from_reset);

		// Next basic period
		current_period++;
		if(current_period == CYCLIC_EXECUTIVE_HYPER_PERIOD) {
			current_period = 0;
			printf("\n****************\n");
			printf("Next hyperperiod");
			printf("\n****************\n");
		}
	}

	printf("\n----------END---------\n");

	return 0;
}
