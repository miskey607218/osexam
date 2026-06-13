#include <stdio.h>
#include <pthread.h>

#define SIZE 4

char buffer1[SIZE];
int in1, out1, count1;
pthread_mutex_t lock1 = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t full1 = PTHREAD_COND_INITIALIZER;
pthread_cond_t empty1 = PTHREAD_COND_INITIALIZER;

char buffer2[SIZE];
int in2, out2, count2;
pthread_mutex_t lock2 = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t full2 = PTHREAD_COND_INITIALIZER;
pthread_cond_t empty2 = PTHREAD_COND_INITIALIZER;

void *producer(void *arg)
{
	char items[] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'};
	int i;
	for (i = 0; i < 8; i++)
	{
		pthread_mutex_lock(&lock1);
		while (count1 == SIZE)
			pthread_cond_wait(&empty1, &lock1);
		buffer1[in1] = items[i];
		in1 = (in1 + 1) % SIZE;
		count1++;
		pthread_cond_signal(&full1);
		pthread_mutex_unlock(&lock1);
	}
	return NULL;
}

void *calculator(void *arg)
{
	int i;
	for (i = 0; i < 8; i++)
	{
		pthread_mutex_lock(&lock1);
		while (count1 == 0)
			pthread_cond_wait(&full1, &lock1);
		char c = buffer1[out1];
		out1 = (out1 + 1) % SIZE;
		count1--;
		pthread_cond_signal(&empty1);
		pthread_mutex_unlock(&lock1);

		c = c - 'a' + 'A';

		pthread_mutex_lock(&lock2);
		while (count2 == SIZE)
			pthread_cond_wait(&empty2, &lock2);
		buffer2[in2] = c;
		in2 = (in2 + 1) % SIZE;
		count2++;
		pthread_cond_signal(&full2);
		pthread_mutex_unlock(&lock2);
	}
	return NULL;
}

void *consumer(void *arg)
{
	int i;
	for (i = 0; i < 8; i++)
	{
		pthread_mutex_lock(&lock2);
		while (count2 == 0)
			pthread_cond_wait(&full2, &lock2);
		char c = buffer2[out2];
		out2 = (out2 + 1) % SIZE;
		count2--;
		pthread_cond_signal(&empty2);
		pthread_mutex_unlock(&lock2);

		printf("%c\n", c);
	}
	return NULL;
}

int main()
{
	pthread_t t1, t2, t3;
	pthread_create(&t1, NULL, producer, NULL);
	pthread_create(&t2, NULL, calculator, NULL);
	pthread_create(&t3, NULL, consumer, NULL);

	pthread_join(t1, NULL);
	pthread_join(t2, NULL);
	pthread_join(t3, NULL);
	return 0;
}