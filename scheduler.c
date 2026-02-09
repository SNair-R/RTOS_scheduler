#include "scheduler.h"

void scheduler_init(Scheduler *sched)
{
    if (sched == NULL)
    {
        return; // handle null pointer
    }

    sched->current_tick = 0;
    sched->task_count = 0;

    for (uint32_t i = 0; i < SCHED_MAX_TASKS; i++)
    {
        sched->tasks[i].fn = NULL;
        sched->tasks[i].ctx = NULL;
        sched->tasks[i].period_ticks = 0;
        sched->next_run_tick[i] = 0;
    }
}

uint32_t scheduler_now(const Scheduler *sched)
{
    if (sched == NULL)
    {
        return 0; // handle null pointer
    }

    return sched->current_tick;
}

bool scheduler_add_task(Scheduler *sched, TaskFn fn, void *ctx, uint32_t period_ticks)
{
    if (sched == NULL || fn == NULL || period_ticks == 0 || sched->task_count >= SCHED_MAX_TASKS)
    {
        return false; // handle invalid input
    }

    uint32_t idx = sched->task_count;
    sched->tasks[idx].fn = fn;
    sched->tasks[idx].ctx = ctx;
    sched->tasks[idx].period_ticks = period_ticks;
    sched->next_run_tick[idx] = sched->current_tick + period_ticks; // schedule first run
    sched->task_count++;
    return true;
}

void scheduler_tick(Scheduler *sched)
{
    if (sched == NULL)
    {
        return; // handle null pointer
    }

    sched->current_tick++;
}

void scheduler_run_due(Scheduler *sched)
{
    if (sched == NULL)
    {
        return; // handle null pointer
    }

    for (uint32_t i = 0; i < sched->task_count; i++)
    {
        Task *t = &sched->tasks[i];

        // defensive: skip empty slots (shouldn't happen if add_task is correct)
        if (t->fn == NULL || t->period_ticks == 0)
        {
            continue;
        }

        // run if due (or overdue)
        if (sched->current_tick >= sched->next_run_tick[i])
        {
            t->fn(t->ctx);

            // schedule the next run time (skip past current_tick if we fell behind)
            do
            {
                sched->next_run_tick[i] += t->period_ticks;
            } while (sched->next_run_tick[i] <= sched->current_tick);
        }
    }
}