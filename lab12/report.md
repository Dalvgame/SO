# Lab 12 - Producer, Consumer and the Other Tools

## Part 1
1. `sem_wait(&empty)` stops the producer: `empty` starts at 4 (the free slots) and goes down with every `put`. At 0 the producer sleeps until the consumer gives a slot back with `sem_post(&empty)`.
2. At the start the **consumer** waits, at `sem_wait(&full)`: `full` starts at 0 because nothing has been put yet.
3. With the mutex locked BEFORE `sem_wait(&empty)`: when the buffer is full the producer holds the mutex and waits for a free slot, but the consumer needs that same mutex to take an item and free a slot. Each one waits for the other: deadlock (the program stops after a few puts and has to be killed with Ctrl-C).

## Part 2
1. The ordinary variable `ready` remembers it (the condition variable does not remember anything; it is only the place where B sleeps).
2. Yes, with `if (!ready)` it still works in this program.
3. A thread that wakes up may find `ready == 0` again: (a) a spurious wakeup (the system may wake a waiting thread without any signal); (b) another thread took the item first (with several consumers, one wakes up, but another took the data before it got the mutex back). With `while` the condition is checked again after every wakeup.

## Part 3
1. `if (++readers == 1) sem_wait(&room);` (the first reader in locks the room) and `if (--readers == 0) sem_post(&room);` (the last reader out opens it). In between, any number of readers can be inside, but a writer cannot get `room`.
2. `readers++` and `readers--` are not atomic: two readers arriving together could both see the wrong value, so for example two readers think they are the first (one blocks forever on `room`) or the last reader does not see 0 and never opens the room for the writers. `rlock` makes the counter changes safe.
3. If readers keep arriving, the counter `readers` never goes to 0, `room` is never released and writer 2 waits forever. This is starvation.

## Part 4
1. Thread one holds mutex A and waits for B. Thread two holds mutex B and waits for A. The circle: one -> (wants) B -> (held by) two -> (wants) A -> (held by) one.
2. Without the sleeps the program usually works and hangs only sometimes. That is worse: the deadlock is still in the code, but it appears rarely and randomly, so it is hard to find, to reproduce and to test.
3. If everybody takes the locks in the same order, nobody can hold a later lock while waiting for an earlier one, so a circle of waiting threads cannot form.

## My runs
```
put 1 (in buffer: 1)
put 2 (in buffer: 2)
put 3 (in buffer: 3)
put 4 (in buffer: 4)
    take 1 (in buffer: 3)
put 5 (in buffer: 4)
    take 2 (in buffer: 3)
put 6 (in buffer: 4)
    take 3 (in buffer: 3)
put 7 (in buffer: 4)
    take 4 (in buffer: 3)
put 8 (in buffer: 4)
    take 5 (in buffer: 3)
    take 6 (in buffer: 2)
    take 7 (in buffer: 1)
    take 8 (in buffer: 0)
B: not ready, I sleep
A: message written
B: I read "hello"
writer 1 writes 10 (alone)
reader 1 reads 10 (readers inside: 1)
reader 2 reads 10 (readers inside: 2)
reader 3 reads 10 (readers inside: 3)
writer 2 writes 20 (alone)
exit code: 124
one: I have A, I want B
one: I have both
two: I have A, I want B
two: I have both
done
exit code: 0
```
