#include <stdio.h>
#include <stdint.h>
#include "scheduler.h"

typedef struct
{
    const char *name;
    Scheduler  *sched;   // so the task can print the current tick
    uint32_t    runs;    // count how many times it ran
} TaskCtx;

static void task_print(void *ctx)
{
    TaskCtx *tctx = (TaskCtx *)ctx;
    tctx->runs++;

    printf("[tick=%u] %s ran (runs=%u)\n",
           scheduler_now(tctx->sched),
           tctx->name,
           tctx->runs);
}

int main(void)
{
    Scheduler sched;
    scheduler_init(&sched);

    TaskCtx a = { .name = "TaskA (period 3)", .sched = &sched, .runs = 0 };
    TaskCtx b = { .name = "TaskB (period 5)", .sched = &sched, .runs = 0 };
    TaskCtx c = { .name = "TaskC (period 7)", .sched = &sched, .runs = 0 };

    scheduler_add_task(&sched, task_print, &a, 3);
    scheduler_add_task(&sched, task_print, &b, 5);
    scheduler_add_task(&sched, task_print, &c, 7);

    // Simulate 25 ticks
    for (uint32_t i = 0; i < 25; i++)
    {
        scheduler_tick(&sched);

        // Intentionally SKIP dispatch on ticks 10, 11, 12 to test "overdue" handling
        uint32_t now = scheduler_now(&sched);
        if (now == 10 || now == 11 || now == 12)
        {
            printf("[tick=%u] (skipping scheduler_run_due)\n", now);
            continue;
        }

        scheduler_run_due(&sched);
    }

    printf("\nFinal run counts:\n");
    printf("  %s: %u\n", a.name, a.runs);
    printf("  %s: %u\n", b.name, b.runs);
    printf("  %s: %u\n", c.name, c.runs);

    return 0;
}
