#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define TERMS 10000000
#define CORES 4

struct param
{
	int start;
	int end;
	double result;
};

void *calc(void *arg)
{
	struct param *p = (struct param *)arg;
	int i;
	double sum = 0.0;
	for (i = p->start; i < p->end; i++)
	{
		double term = 1.0 / (2 * i + 1);
		if (i % 2 == 0)
			sum += term;
		else
			sum -= term;
	}
	p->result = sum;
	return NULL;
}

int main()
{
	pthread_t tid[CORES];
	struct param params[CORES];

	int chunk = TERMS / CORES;
	int i;
	for (i = 0; i < CORES; i++)
	{
		params[i].start = i * chunk;
		params[i].end = (i == CORES - 1) ? TERMS : (i + 1) * chunk;
		params[i].result = 0.0;
		pthread_create(&tid[i], NULL, calc, &params[i]);
	}

	double total = 0.0;
	for (i = 0; i < CORES; i++)
	{
		pthread_join(tid[i], NULL);
		total += params[i].result;
	}

	printf("%.7f\n", 4.0 * total);
	return 0;
}