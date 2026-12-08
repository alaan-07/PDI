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

// Task code T1
void Task1(void)
{
	printf(" Start T1\n");
	print_date_time_from_Y2K(GetUniversalTime_Y2K());
	emu_execution_time(1000); //execution time 1000 ms
	printf(" End T1\n");
	print_date_time_from_Y2K(GetUniversalTime_Y2K());
}

// Task code T2
void Task2(void)
{
	printf(" Start T2\n");
	print_date_time_from_Y2K(GetUniversalTime_Y2K());
	emu_execution_time(300); //execution time 300 ms
	printf(" End T2\n");
	print_date_time_from_Y2K(GetUniversalTime_Y2K());
}

// Task code T3
void Task3(void)
{
	printf(" Start T3\n");
	print_date_time_from_Y2K(GetUniversalTime_Y2K());
	emu_execution_time(500); //execution time 500 ms
	printf(" End T3\n");
	print_date_time_from_Y2K(GetUniversalTime_Y2K());
}

// Definition of the configuration macros
// CLINT_CLOCK is 10000000
#define CYCLIC_EXECUTIVE_PERIOD_IN_SECONDS 2
#define CYCLIC_EXECUTIVE_PERIOD_IN_TICKS (CYCLIC_EXECUTIVE_PERIOD_IN_SECONDS\
					  * CLINT_CLOCK)

#define CYCLIC_EXECUTIVE_HYPER_PERIOD 6
#define CYCLIC_EXECUTIVE_TASKS_NUMBER 3

// Two-dimensional function pointer array to define
// the sequence of tasks of the cyclic executive
void (*cyclic_executive [CYCLIC_EXECUTIVE_HYPER_PERIOD]
                        [CYCLIC_EXECUTIVE_TASKS_NUMBER+1])(void) = {
				{Task1,Task2,Task3,NULL},
				{Task1,NULL,NULL,NULL},
				{Task2,Task1,Task3,NULL},
				{Task1,Task2,NULL,NULL},
				{Task1,Task3,NULL,NULL},
				{Task2,Task1,NULL,NULL}
};

// Main function
int main()
{
	// Declaration of control variables of the cyclic executive
	uint8_t current_period=0;
	int task_index=0;
	uint64_t next_period_in_ticks_from_reset;

	// Initialisation of the timing service and taking of absolute reference
	// of the number of ticks since system reset

	// Init Timing Service
	InitMonotonicClock(date_time_to_Y2K(12, 10, 26, 12, 40, 0 ));  // 12/10/2026 12:40

	//Get Absolute reference
	next_period_in_ticks_from_reset = get_ticks_from_reset();

	while(1) {
		task_index=0; //set to 0 at the start of each basic period

		printf("\nStart period: %d\n", current_period );
		print_date_time_from_Y2K(GetUniversalTime_Y2K());

		// Control the execution of the tasks of each basic period
		while( cyclic_executive[current_period][task_index] != NULL ) {
			cyclic_executive[current_period][task_index]();
			task_index++;
		}

		// Synchronisation with the start of the next basic period
		// Update Absolute reference with next period
		next_period_in_ticks_from_reset += CYCLIC_EXECUTIVE_PERIOD_IN_TICKS;
		wait_until(next_period_in_ticks_from_reset);

		//Next basic period
		current_period++;
		if(current_period==CYCLIC_EXECUTIVE_HYPER_PERIOD) {
			current_period=0;
			printf("\n****************\n");
			printf("Next hyperperiod");
			printf("\n****************\n");
		}
	}

	printf("\n----------END---------\n");

return 0;
}
