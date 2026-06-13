#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

#define SIZE 4

char buffer1[SIZE];
int in1, out1;
sem_t empty1, full1, mutex1;

char buffer2[SIZE];
int in2, out2;
sem_t empty2, full2, mutex2;

void *producer(void *arg)
{
	char items[] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'};
	int i;
	for (i = 0; i < 8; i++)
	{
		sem_wait(&empty1);
		sem_wait(&mutex1);
		buffer1[in1] = items[i];
		in1 = (in1 + 1) % SIZE;
		sem_post(&mutex1);
		sem_post(&full1);
	}
	return NULL;
}

void *calculator(void *arg)
{
	int i;
	for (i = 0; i < 8; i++)
	{
		sem_wait(&full1);
		sem_wait(&mutex1);
		char c = buffer1[out1];
		out1 = (out1 + 1) % SIZE;
		sem_post(&mutex1);
		sem_post(&empty1);

		c = c - 'a' + 'A';

		sem_wait(&empty2);
		sem_wait(&mutex2);
		buffer2[in2] = c;
		in2 = (in2 + 1) % SIZE;
		sem_post(&mutex2);
		sem_post(&full2);
	}
	return NULL;
}

void *consumer(void *arg)
{
	int i;
	for (i = 0; i < 8; i++)
	{
		sem_wait(&full2);
		sem_wait(&mutex2);
		char c = buffer2[out2];
		out2 = (out2 + 1) % SIZE;
		sem_post(&mutex2);
		sem_post(&empty2);

		printf("%c\n", c);
	}
	return NULL;
}

int main()
{
	sem_init(&empty1, 0, SIZE);
	sem_init(&full1, 0, 0);
	sem_init(&mutex1, 0, 1);

	sem_init(&empty2, 0, SIZE);
	sem_init(&full2, 0, 0);
	sem_init(&mutex2, 0, 1);

	pthread_t t1, t2, t3;
	pthread_create(&t1, NULL, producer, NULL);
	pthread_create(&t2, NULL, calculator, NULL);
	pthread_create(&t3, NULL, consumer, NULL);

	pthread_join(t1, NULL);
	pthread_join(t2, NULL);
	pthread_join(t3, NULL);

	sem_destroy(&empty1);
	sem_destroy(&full1);
	sem_destroy(&mutex1);
	sem_destroy(&empty2);
	sem_destroy(&full2);
	sem_destroy(&mutex2);
	return 0;
}