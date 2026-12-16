*This project has been created as part of the 42 curriculum by eamaral-.*

# Codexion

## Description

Codexion is a C concurrency simulation in which coder threads compete for neighboring USB dongles to compile. It models synchronization, cooldowns, FIFO and EDF arbitration, debugging, refactoring, and burnout deadlines. The simulation ends when a coder burns out or every coder reaches the required number of compiles.

## Instructions

Build from the repository root with `make`. The executable is named `codexion`.

Run it with all eight required arguments:

```text
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

All numeric arguments must be positive decimal integers. The scheduler must be exactly `fifo` or `edf`. For example:

```text
./codexion 4 800 150 100 100 3 20 edf
```

Use `make clean` to remove object files, `make fclean` to remove the executable as well, and `make re` to rebuild from scratch.

## Blocking cases handled

- **Deadlock:** coders acquire their two dongles in ascending dongle-index order, preventing circular wait in the ring.
- **Duplicate acquisition:** each dongle's `taken` state and request heap are accessed while holding that dongle's mutex.
- **Starvation and arbitration:** requests are stored in a bounded binary heap per dongle. FIFO uses monotonically increasing request tickets; EDF uses `last_compile_start + time_to_burnout`, with coder ID as a deterministic tie-breaker.
- **Cooldown:** release records a dongle's next available time. The head request waits on its condition variable until that time; it cannot bypass an earlier-priority request.
- **Burnout:** a separate monitor checks incomplete coders at 1 ms intervals and stops the simulation when a deadline expires. Coders that have already met their compile quota are not treated as burned out while other coders finish.
- **Logging:** a dedicated mutex serializes state and burnout messages so lines do not interleave.
- **Shutdown:** stop-state changes wake dongle waiters, and the main thread joins coder and monitor threads before destroying synchronization primitives or freeing simulation data.

## Thread synchronization mechanisms

- Each dongle has a `pthread_mutex_t` protecting its availability, cooldown timestamp, and priority queue. Its `pthread_cond_t` lets waiting coders sleep until a dongle is released, its cooldown expires, or shutdown begins.
- `pthread_cond_timedwait` is used when the highest-priority request is waiting only for cooldown; otherwise coders use `pthread_cond_wait`. The heap is changed only while the matching dongle mutex is locked.
- A simulation-level state mutex protects the stop flag, compile counters, compile-start timestamps, and FIFO ticket allocation. The monitor reads and updates these values under the same mutex.
- A separate logging mutex protects complete output lines. Logging checks the stop state while holding the logging lock, while burnout is printed explicitly by the monitor after it requests shutdown.
- For example, a coder must become the heap's top request and observe the dongle as both released and out of cooldown before it can mark the dongle taken. Competing coders cannot pass that check concurrently because it is performed under the dongle mutex.

## Resources

- The Codexion project subject, version 1.5.
- The Linux man-pages project: `pthread_create(3)`, `pthread_mutex_lock(3)`, `pthread_cond_wait(3)`, and `pthread_cond_timedwait(3)`.
- The Open Group Base Specifications, POSIX Threads (pthreads).
- AI assistance was used to review the existing project structure against the subject, identify incomplete synchronization paths, and suggest implementation and validation steps. The project author remains responsible for understanding, reviewing, and testing all submitted code.
