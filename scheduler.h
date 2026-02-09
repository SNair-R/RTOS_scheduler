#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define SCHED_MAX_TASKS 10 // maximum amount of tasks the scheduler can handle

typedef void (*TaskFn)( void *ctx); // set up function pointer type for task functions

typedef struct 
{
    TaskFn fn; // what function to call
    void *ctx; // context for the function
    uint32_t period_ticks; // how often to call the function (in ticks)
} Task;

typedef struct 
{
    uint32_t current_tick; // current tick count
    Task tasks[SCHED_MAX_TASKS]; // array of tasks to run (assuming max 10 tasks)
    uint32_t task_count; // number of tasks currently scheduled
    uint32_t next_run_tick[SCHED_MAX_TASKS]; // internal runtime state to track when each task should run next
} Scheduler;

void scheduler_init(Scheduler *sched); // initialize the scheduler
bool scheduler_add_task(Scheduler *sched, TaskFn fn, void *ctx, uint32_t period_ticks); // add a task to the scheduler
void scheduler_tick(Scheduler *sched); // advance the scheduler by one tick
void scheduler_run_due(Scheduler *sched); // run tasks that are due to run at the current tick
uint32_t scheduler_now(const Scheduler *sched); // get the current tick count

#endif // SCHEDULER_H