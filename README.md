*This project has been created as part of the 42 curriculum by eamaral-.*

# Codexion

## Description

Codexion is a concurrency simulation written in C in which multiple coder threads compete for neighboring USB dongles to compile.

Each coder must acquire both adjacent dongles before compiling. After releasing them, the dongles remain unavailable for a configurable cooldown period.

The simulation supports two scheduling policies:

- **FIFO (First In, First Out):** requests are processed according to their arrival order.
- **EDF (Earliest Deadline First):** eligible requests are prioritized according to the closest burnout deadline.

Codexion also simulates debugging, refactoring, and burnout deadlines. A dedicated monitor thread checks coder deadlines and stops the simulation when a coder burns out or when all coders complete their required number of compilations.

## Instructions

### Compilation

Build the project from the repository root:

```bash
make
```

The executable is named `codexion`.

Useful Makefile commands:

| Command | Description |
|---|---|
| `make` | Compile the project. |
| `make clean` | Remove object files. |
| `make fclean` | Remove object files and the executable. |
| `make re` | Clean and rebuild the project. |

### Execution

Run the executable with eight arguments:

```text
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

### Arguments

| Argument | Description | Constraints |
|---|---|---|
| `number_of_coders` | Number of coder threads in the simulation. | 1–200 |
| `time_to_burnout` | Maximum time a coder can go without starting a compilation before burning out. | Positive integer |
| `time_to_compile` | Time required to complete a compilation. | Positive integer |
| `time_to_debug` | Time spent debugging after a compilation. | Non-negative integer |
| `time_to_refactor` | Time spent refactoring after debugging. | Non-negative integer |
| `number_of_compiles_required` | Number of successful compilations each coder must complete. | Positive integer |
| `dongle_cooldown` | Time a dongle remains unavailable after being released. | Non-negative integer |
| `scheduler` | Scheduling policy used to arbitrate requests. | `fifo` or `edf` |

All numeric arguments must be decimal integers within the supported integer range. The scheduler argument is case-sensitive.

All time values are expressed in milliseconds.

### Example

```bash
./codexion 4 800 150 100 100 3 20 edf
```

This starts a simulation with four coders, an 800 ms burnout deadline, a 150 ms compilation time, 100 ms of debugging, 100 ms of refactoring, three required compilations per coder, a 20 ms dongle cooldown, and EDF scheduling.

## Blocking cases handled

- **Deadlock:** coders acquire their two adjacent dongles in ascending dongle-index order, preventing circular wait.
- **Duplicate acquisition:** dongle availability is protected by mutexes. A dongle cannot be acquired by multiple coders simultaneously.
- **Atomic pair acquisition:** the scheduler reserves both dongles together. A coder cannot start compiling with only one dongle.
- **FIFO arbitration:** requests receive monotonically increasing tickets. Only the oldest pending request can be granted, preserving strict FIFO ordering.
- **EDF arbitration:** the scheduler selects the eligible request with the earliest burnout deadline. Ties are resolved by request ticket and coder ID.
- **Cooldown:** each dongle records its next available timestamp when released. The scheduler waits until the required pair is available and out of cooldown.
- **Burnout:** a dedicated monitor checks coder deadlines at 1 ms intervals. Coders that have already completed their required compilations are excluded from burnout detection.
- **Logging:** a dedicated logging mutex serializes output, preventing messages from different threads from interleaving.
- **Shutdown:** changing the simulation stop state wakes scheduler waiters. The main thread joins all created coder threads and the monitor before destroying synchronization primitives and freeing allocated resources.

## Thread synchronization mechanisms

Codexion uses POSIX threads and synchronization primitives to coordinate concurrent access to shared resources.

- **Dongle mutexes:** each dongle has a `pthread_mutex_t` protecting its availability state and cooldown timestamp.
- **Scheduler mutex:** a simulation-level `pthread_mutex_t` protects the request heap and coordinates request insertion, dispatch, dongle reservation, and waiting.
- **Scheduler condition variable:** a `pthread_cond_t` wakes waiting coders when requests change, dongles are released, cooldowns expire, or the simulation stops.
- **Timed condition waits:** `pthread_cond_timedwait` allows the scheduler to sleep until the next relevant cooldown expiration instead of continuously polling.
- **State mutex:** protects the simulation stop flag, compile counters, compile-start timestamps, and shared runtime state.
- **Logging mutex:** serializes complete output messages and coordinates logging with shutdown.
- **Monitor thread:** independently checks burnout deadlines and triggers simulation shutdown when necessary.

The scheduler mutex coordinates access to the request heap and dongle reservations. Dongle mutexes are acquired in a consistent order whenever both resources need to be inspected or reserved, preventing lock-order deadlocks.

The main thread is responsible for joining all created threads before cleanup, ensuring that shared resources are not destroyed while still in use.

## Resources

- The Codexion project subject, version 1.5.
- Linux man-pages: `pthread_create(3)`, `pthread_join(3)`, `pthread_mutex_lock(3)`, `pthread_cond_wait(3)`, and `pthread_cond_timedwait(3)`.
- The Open Group Base Specifications, POSIX Threads (pthreads).

AI assistance was used to review the project structure against the subject, identify synchronization and concurrency issues, and suggest implementation and validation approaches. The project author remains responsible for understanding, reviewing, and testing all submitted code.