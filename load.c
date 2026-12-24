// Closed-loop HTTP/1.1 load for a server on this machine:
//     load PORT THREADS CLIENTS SECONDS reuse|close PATH WARMUP
// Every client waits for its answer before it asks again. Prints requests per
// second and latency in microseconds. With close, latency includes connecting.
#define _GNU_SOURCE
#include <arpa/inet.h>
#include <errno.h>
#include <netinet/tcp.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

enum { SLOTS = 200000 }; // one for each microsecond

typedef struct {
    int fd, got, need, sent;
    long start;
    char text[8192];
} Client;

typedef struct {
    int clients;
    long good, bad, *slots;
} Job;

static int port, reuse, length;
static double warmup, seconds;
static char request[2048];

static long now(void) {
    struct timespec time;
    clock_gettime(CLOCK_MONOTONIC, &time);
    return time.tv_sec * 1000000000L + time.tv_nsec;
}

static void dial(int poll, Client *c) {
    struct sockaddr_in address = {.sin_family = AF_INET, .sin_port = htons(port), .sin_addr.s_addr = htonl(INADDR_LOOPBACK)};
    struct epoll_event event = {.events = EPOLLIN | EPOLLOUT | EPOLLET, .data.ptr = c};
    int yes = 1;
    c->fd = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0);
    c->got = c->need = c->sent = 0;
    c->start = now();
    setsockopt(c->fd, IPPROTO_TCP, TCP_NODELAY, &yes, sizeof yes);
    if ((connect(c->fd, (void *)&address, sizeof address) && errno != EINPROGRESS) || epoll_ctl(poll, EPOLL_CTL_ADD, c->fd, &event)) {
        perror("connect");
        exit(1);
    }
}

static void ask(Job *job, Client *c) {
    c->got = c->need = 0;
    c->sent = 1;
    if (write(c->fd, request, length) != length) job->bad++;
}

// 1 when the whole answer is here, 0 to wait for more, -1 when it cannot come.
static int receive(Client *c) {
    for (;;) {
        int count = read(c->fd, c->text + c->got, sizeof c->text - c->got - 1);
        if (count < 0 && errno == EAGAIN) return 0;
        if (count <= 0) return -1;
        c->got += count;
        c->text[c->got] = 0;
        if (!c->need) {
            char *body = strstr(c->text, "\r\n\r\n"), *size = strcasestr(c->text, "\r\ncontent-length:");
            if (!body) continue;
            if (!size || size > body) return -1;
            c->need = body + 4 - c->text + atoi(size + 17);
        }
        if (c->got >= c->need) return 1;
    }
}

static void *work(void *argument) {
    Job *job = argument;
    Client *clients = calloc(job->clients, sizeof *clients);
    int poll = epoll_create1(0);
    long begin = now() + warmup * 1e9, end = begin + seconds * 1e9;
    struct epoll_event events[256];
    for (int i = 0; i < job->clients; i++) dial(poll, &clients[i]);
    while (now() < end) {
        int count = epoll_wait(poll, events, 256, 100), state;
        for (int i = 0; i < count; i++) {
            Client *c = events[i].data.ptr;
            if (!c->sent && events[i].events & EPOLLOUT) ask(job, c);
            while ((state = receive(c)) != 0) {
                long time = now(), micros = (time - c->start) / 1000;
                if (state < 0 || strncmp(c->text, "HTTP/1.1 200", 12)) {
                    job->bad++;
                } else if (time >= begin && time < end) {
                    job->good++;
                    job->slots[micros < SLOTS ? micros : SLOTS - 1]++;
                }
                if (state < 0 || !reuse) {
                    close(c->fd);
                    dial(poll, c);
                    break;
                }
                c->start = time;
                ask(job, c);
            }
        }
    }
    return NULL;
}

int main(int count, char **args) {
    if (count != 8) return 2;
    port = atoi(args[1]);
    int threads = atoi(args[2]), clients = atoi(args[3]);
    seconds = atof(args[4]);
    reuse = !strcmp(args[5], "reuse");
    warmup = atof(args[7]);
    length = snprintf(request, sizeof request, "GET %s HTTP/1.1\r\nHost: localhost\r\n%s\r\n", args[6], reuse ? "" : "Connection: close\r\n");
    pthread_t running[threads];
    Job jobs[threads];
    long good = 0, bad = 0, seen = 0, *slots = calloc(SLOTS, sizeof *slots);
    for (int i = 0; i < threads; i++) {
        jobs[i] = (Job){clients / threads + (i < clients % threads), 0, 0, calloc(SLOTS, sizeof(long))};
        pthread_create(&running[i], NULL, work, &jobs[i]);
    }
    for (int i = 0; i < threads; i++) {
        pthread_join(running[i], NULL);
        good += jobs[i].good;
        bad += jobs[i].bad;
        for (int k = 0; k < SLOTS; k++) slots[k] += jobs[i].slots[k];
    }
    double part[] = {0.5, 0.99, 0.999, 1};
    int at[4] = {0};
    for (int k = 0, next = 0; k < SLOTS && next < 4; k++) {
        seen += slots[k];
        while (next < 4 && seen >= part[next] * good) at[next++] = k;
    }
    printf("{\"rps\":%.0f,\"p50\":%d,\"p99\":%d,\"p999\":%d,\"max\":%d,\"bad\":%ld}\n", good / seconds, at[0], at[1], at[2], at[3], bad);
}
