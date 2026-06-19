#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define TERMS 10000000

struct param {
    int start;
    int end;
    double result;
};

void *calc(void *arg)
{
    struct param *p = (struct param *)arg;
    double sum = 0.0;
    for (int i = p->start; i < p->end; i++) {
        double term = 1.0 / (2.0 * i + 1.0);
        if (i % 2 == 0) sum += term;
        else            sum -= term;
    }
    p->result = sum;
    return NULL;
}

int main()
{
    int N;
    printf("请输入线程数 N: ");
    scanf("%d", &N);

    pthread_t *tid = malloc(N * sizeof(pthread_t));
    struct param *params = malloc(N * sizeof(struct param));

    struct timespec t1, t2;
    clock_gettime(CLOCK_MONOTONIC, &t1);

    int chunk = TERMS / N;
    for (int i = 0; i < N; i++) {
        params[i].start = i * chunk;
        params[i].end = (i == N - 1) ? TERMS : (i + 1) * chunk;
        params[i].result = 0.0;
        pthread_create(&tid[i], NULL, calc, &params[i]);
    }

    double total = 0.0;
    for (int i = 0; i < N; i++) {
        pthread_join(tid[i], NULL);
        total += params[i].result;
    }

    clock_gettime(CLOCK_MONOTONIC, &t2);
    double elapsed = (t2.tv_sec - t1.tv_sec) + (t2.tv_nsec - t1.tv_nsec) / 1e9;

    printf("N=%-3d  pi=%.7f  time=%.4fs\n", N, 4.0 * total, elapsed);

    free(tid);
    free(params);
    return 0;
}