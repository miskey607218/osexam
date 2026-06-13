#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

struct param
{
	int *array;
	int start;
	int end;
};

void *selection_sort(void *arg)
{
	struct param *p = (struct param *)arg;
	int i, j, min_idx, tmp;
	for (i = p->start; i < p->end - 1; i++)
	{
		min_idx = i;
		for (j = i + 1; j < p->end; j++)
			if (p->array[j] < p->array[min_idx])
				min_idx = j;
		tmp = p->array[i];
		p->array[i] = p->array[min_idx];
		p->array[min_idx] = tmp;
	}
	return NULL;
}

void merge(int *array, int start, int mid, int end)
{
	int *tmp = (int *)malloc((end - start) * sizeof(int));
	int i = start, j = mid, k = 0;
	while (i < mid && j < end)
	{
		if (array[i] < array[j])
			tmp[k++] = array[i++];
		else
			tmp[k++] = array[j++];
	}
	while (i < mid)
		tmp[k++] = array[i++];
	while (j < end)
		tmp[k++] = array[j++];
	for (i = 0; i < k; i++)
		array[start + i] = tmp[i];
	free(tmp);
}

void parallel_sort(int *array, int size)
{
	pthread_t tid[2];
	struct param p[2];

	p[0].array = array;
	p[0].start = 0;
	p[0].end = size / 2;

	p[1].array = array;
	p[1].start = size / 2;
	p[1].end = size;

	pthread_create(&tid[0], NULL, selection_sort, &p[0]);
	pthread_create(&tid[1], NULL, selection_sort, &p[1]);
	pthread_join(tid[0], NULL);
	pthread_join(tid[1], NULL);

	merge(array, 0, size / 2, size);
}

int main()
{
	int array[8] = {3, 1, 2, 4, 5, 6, 7, 0};
	parallel_sort(array, 8);
	int i;
	for (i = 0; i < 8; i++)
		printf("%d\n", array[i]);
	return 0;
}