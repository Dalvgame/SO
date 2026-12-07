#include <stdio.h>
#include <pthread.h>

#define N 1000000
#define THREADS 4
long counter = 0;  // Shared by all four threads

void *work(void *arg)
{
  long id = (long)arg;
  printf("thread %ld sees counter = %ld\n", id, counter);

  for (int i = 0; i < N; i++)
    counter++;  // Deliberately unprotected: this is the race

  return NULL;
}

int main(void)
{
  pthread_t t[THREADS];

  for (long i = 0; i < THREADS; i++)
    pthread_create(&t[i], NULL, work, (void *)(i + 1));
  for (int i = 0; i < THREADS; i++)
    pthread_join(t[i], NULL);

  printf("expected: %d\n", THREADS * N);
  printf("counter: %ld\n", counter);
  return 0;
}
