---

# Cooperative RTOS-Style Scheduler (C)

## Overview

This project implements a **cooperative RTOS-style task scheduler** in C, designed to simulate embedded firmware behavior on a PC.
It emphasizes **deterministic memory usage**, **explicit time management**, and **clear separation of concerns**, making it suitable for embedded systems and firmware internship portfolios.

The scheduler is **non-preemptive** and **tick-driven**, similar to a superloop or cyclic executive found in many microcontroller-based systems.

---

## Key Features

* ✅ Cooperative (non-preemptive) scheduling
* ✅ Fixed-size task table (no dynamic allocation)
* ✅ Explicit tick-based timebase
* ✅ Deterministic memory usage
* ✅ Single stack, no context switching
* ✅ Clean `.h` / `.c` separation
* ✅ Designed for later integration with logging and memory pools

---

## Design Constraints

This project intentionally follows embedded-style constraints:

* ❌ No `malloc` / `free`
* ❌ No OS threads
* ❌ No interrupts (tick is simulated)
* ❌ No preemption
* ✅ Fixed memory footprint
* ✅ Predictable execution behavior

---

## Scheduler Model

* Tasks are registered with a **fixed execution period (in ticks)**
* A global tick counter represents system time
* Tasks run **to completion**
* The scheduler:

  * Advances time via `scheduler_tick()`
  * Dispatches ready tasks via `scheduler_run_due()`
* Tasks are checked and executed in **fixed order**

---

## API Overview

### Task Function Type

```c
typedef void (*TaskFn)(void *ctx);
```

Each task:

* Is a function pointer
* Receives a user-defined context pointer
* Stores no internal state

---

### Task Configuration Structure

```c
typedef struct
{
    TaskFn    fn;
    void     *ctx;
    uint32_t  period_ticks;
} Task;
```

This structure contains **configuration only** — no runtime state.

---

### Scheduler Structure

```c
#define SCHED_MAX_TASKS 10

typedef struct
{
    uint32_t current_tick;
    Task     tasks[SCHED_MAX_TASKS];
    uint32_t task_count;

    uint32_t next_run_tick[SCHED_MAX_TASKS];
} Scheduler;
```

* Runtime scheduling state is owned by the scheduler
* `next_run_tick[]` tracks when each task should run next
* Tasks remain configuration-only

---

## Core Functions

```c
void     scheduler_init(Scheduler *sched);
bool     scheduler_add_task(Scheduler *sched, TaskFn fn, void *ctx, uint32_t period_ticks);
void     scheduler_tick(Scheduler *sched);
void     scheduler_run_due(Scheduler *sched);
uint32_t scheduler_now(const Scheduler *sched);
```

### Execution Model

```c
while (1)
{
    scheduler_tick(&sched);
    scheduler_run_due(&sched);
}
```

This mirrors how a real embedded system might separate:

* a hardware timer interrupt (tick)
* foreground task dispatch (main loop)

---

## Scheduling Behavior

* Tasks run when `current_tick >= next_run_tick`
* If a task is overdue, it runs **once** and is rescheduled forward
* Missed ticks do **not** cause task “catch-up storms”
* Task execution order is deterministic and fixed

---

## Example Output

```
[tick=3] TaskA (period 3) ran
[tick=5] TaskB (period 5) ran
[tick=7] TaskC (period 7) ran
```

When multiple tasks are due at the same tick, they execute in the order they were added.

---

## Building and Running

### Compile

```bash
gcc -Wall -Wextra -std=c11 scheduler.c main.c -o test
```

### Run

```bash
./test
```

---

## Intended Extensions

This scheduler is designed to integrate cleanly with:

* 🔹 Fixed-size memory pool allocators
* 🔹 Ring-buffer event loggers
* 🔹 Task overrun / lateness detection
* 🔹 Simulated interrupts or jitter
* 🔹 Power-aware idle loops

---

## Why This Project

This project demonstrates:

* Embedded-style API design
* RTOS fundamentals without OS dependencies
* Deterministic system behavior
* Clean separation of configuration vs runtime state

It is intended as a **learning tool and portfolio project**, not a full RTOS replacement.

---

## License

MIT License

---

