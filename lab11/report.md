# Lab 11 - The Race and the Semaphore

## Part 1
1. `counter++` is really three steps: (1) load the value of counter from memory into a register, (2) add 1 to the register, (3) store the register back into memory.
2. Both threads load the same value, for example 5. Each adds 1 and gets 6. Both store 6. Two additions were made, but the counter grew only by one: one addition is lost.
3. The threads are switched by the scheduler at moments that depend on timing, so the places where the steps interleave are different at every run, and so is the number of lost additions.

## Part 2
1. Yes: mutex and sem give 2000000 every time (3 runs each).
2. With `sem_init(&s, 0, 2)` two threads can pass `sem_wait` at the same time, so both are inside the critical section and the race returns: the result is again below 2000000. A semaphore starting at 1 is a lock; starting at 2 it lets two in.
3. Every lock and unlock is an atomic operation that costs time, and when the other thread holds the lock the thread must wait (and may be put to sleep by the kernel). The unprotected version is fast, but wrong.

## Part 3
1. With start value 1, `sem_wait` does not block, so B does not wait for A: it reads the message before A wrote it, and prints an empty string: `B: I read ""`.
2. A semaphore that starts at 0 is a closed door: whoever calls `sem_wait` waits until somebody has done `sem_post`, so it means "wait until the event has happened".

## Part 4
1. The largest value of `inside` is 3. The line `sem_init(&places, 0, PLACES);` together with `sem_wait(&places);` guarantees it: only 3 cars can take a place, the fourth waits until one gives it back with `sem_post`.
2. With PLACES 1 the semaphore becomes a lock (a mutex): only one car at a time is inside.

## My runs
```
counter = 2000000 (expected 2000000)
counter = 2000000 (expected 2000000)
counter = 2000000 (expected 2000000)
counter = 2000000 (expected 2000000)
counter = 2000000 (expected 2000000)
B: waiting for the message...
A: message written
B: I read "hello"
```
