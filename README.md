*This project has been created as part of the 42 curriculum by ayteyssi.*

# Codexion

> Master the race for resources before the deadline masters you.

## Description

Codexion is a concurrency simulation written in C. A group of **coders** sit around a
circular co-working hub and continuously cycle through three states: **compiling**,
**debugging**, and **refactoring**. In the center of the hub lies a shared **Quantum
Compiler**, and on the table sit as many **USB dongles** as there are coders — one
dongle placed between each pair of neighboring coders.

To compile, a coder needs to hold **two dongles simultaneously** (the one on their left
and the one on their right). Each coder is represented by its own thread
(`pthread_create`), and dongle access is protected by mutexes to prevent two coders from taking the same dongle at once.

A coder who does not start compiling within `time_to_burnout` milliseconds of the
start of their last compile (or the start of the simulation) **burns out**, which
immediately stops the whole simulation. A dedicated **monitor thread** is responsible
for detecting this burnout and reporting it within 10 ms of the actual event.

The simulation also enforces a **dongle cooldown**: once released, a dongle cannot be
picked up again until `dongle_cooldown` milliseconds have elapsed. Access to contested
dongles is arbitrated by a configurable **scheduler**, either `fifo` (first come, first
served) or `edf` (earliest deadline first, based on each coder's burnout deadline).

The simulation ends either when a coder burns out, or once every coder has compiled at
least `number_of_compiles_required` times.

## Instructions

### Compilation

```bash
make
```

This builds the `codexion` binary using the flags `-Wall -Wextra -Werror -pthread`.

Other available Makefile rules:

```bash
make all      # build the project
make clean    # remove object files
make fclean   # remove object files and the binary
make re       # rebuild from scratch
```

### Usage

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

| Argument | Description |
|---|---|
| `number_of_coders` | Number of coders (and number of dongles) sitting at the hub |
| `time_to_burnout` | Time in ms before a coder burns out if they haven't started compiling |
| `time_to_compile` | Time in ms a coder spends compiling (holding two dongles) |
| `time_to_debug` | Time in ms a coder spends debugging |
| `time_to_refactor` | Time in ms a coder spends refactoring |
| `number_of_compiles_required` | Simulation stops once every coder reaches this many compiles |
| `dongle_cooldown` | Time in ms a dongle stays unavailable after being released |
| `scheduler` | Dongle arbitration policy: `fifo` or `edf` |

Example:

```bash
./codexion 7 800 200 200 200 7 60 edf
```

All arguments are mandatory and validated; invalid input (negative numbers(or 0 for `number_of_coders` and `number_of_compiles_required`),
non-integers, or a scheduler other than `fifo`/`edf`) is rejected.

## Resources

### Documentation & references

- man pages for `pthread_create`, `pthread_join`, `pthread_mutex_init`, `pthread_cond_broadcast`, ect...
- [Introduction to C multithreading](https://www.geeksforgeeks.org/c/multithreading-in-c/)


### AI was used for:

- Understanding new concepts (explaining functions, give simple examples)
- Helping to create and structure this `README.md`


## Blocking cases handled

- **Deadlock**: A deadlock case happens when different `threads` need to lock multiple `mutexes` at the same time.

  To prevent this kind of problem, `threads` need to lock these `mutexes` in the same order, so there will be no possibility that a thread locks one mutex, and another thread locks the other mutex.

- **`edf`'s optimization**: In order for `edf` to always work the same way, and in the most optimal conditions. Some adjustements have been made to the program's start.

  `Coders` with uneven `ids` start before the other `coders`. This prevent the `coders` to be *asynchronous*, which would lead in a longer and less optimized program.

  This has been implemented to comply with the following rule: `"The program must guarantee liveness: no coder should be starved of dongles and burn out under edf scheduling, provided the parameters are feasible." (subject page 12)`.


## Thread synchronization mechanisms

- **Program start**: At the program start, every `thread` wait until the `monitor thread` (which is the last to be created) starts working. This has been implemented using `pthread_cond_timedwait`.

- **Cooldown handling**: `usleep` has not been used because of it's *straightforwardness*. The thing is that we need the coder to stop their tasks if another coder burns out. Which is not possible in a clean way using `usleep`.

  Instead, the internal function `wait` replaces `usleep`. This function uses `pthread_cond_timedwait` in order to be able to detect a burnout in case the monitor detects one.
