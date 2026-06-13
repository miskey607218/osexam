#include <stdio.h>
#include <pthread.h>

#define TERMS 10000000

double part1, part2;

void *calc(void *arg)
{
	int start = *(int *)arg;
	int i;
	for (i = start; i < TERMS; i++)
	{
		double term = 1.0 / (2 * i + 1);
		if (i % 2 == 0)
			part2 += term;
		else
			part2 -= term;
	}
	return NULL;
}

int main()
{
	pthread_t tid;

	int start = TERMS / 2;
	pthread_create(&tid, NULL, calc, &start);

	int i;
	for (i = 0; i < start; i++)
	{
		double term = 1.0 / (2 * i + 1);
		if (i % 2 == 0)
			part1 += term;
		else
			part1 -= term;
	}

	pthread_join(tid, NULL);

	double pi = 4.0 * (part1 + part2);
	printf("%.7f\n", pi);
	return 0;
}