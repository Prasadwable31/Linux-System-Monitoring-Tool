#include<stdio.h>
#include<unistd.h>
#include<fcntl.h>
#include<string.h>
#include "monitor.h"

#define CPU_LIMIT 80
#define BUFFER_SIZE 256

void helper(long long *user, long long *nice, long long *system,
            long long *idle, long long *iowait, long long *irq,
            long long *softirq)
{
    int fd = 0;
    char Buffer[BUFFER_SIZE];

    memset(Buffer, '\0', BUFFER_SIZE);

    fd = open("/proc/stat", O_RDONLY);

    if(fd == -1)
    {
        printf("Unable to open System file\n");
        return;
    }

    int bytes = read(fd, Buffer, BUFFER_SIZE - 1);

    sscanf(Buffer, "cpu %lld %lld %lld %lld %lld %lld %lld", user, nice, system, idle, iowait, irq, softirq);

    close(fd);
}

float cpu_usgae()
{
    long long user1, nice1, system1, idle1, iowait1, irq1, softirq1;
    long long user2, nice2, system2, idle2, iowait2, irq2, softirq2;

    long long Total1 = 0, Total2 = 0;
    float cpu_usage = 0;

    helper(&user1, &nice1, &system1, &idle1, &iowait1, &irq1, &softirq1);
    sleep(1);
    helper(&user2, &nice2, &system2, &idle2, &iowait2, &irq2, &softirq2);

    Total1 = user1 + nice1 + system1 + idle1 + iowait1 + irq1 + softirq1;
    Total2 = user2 + nice2 + system2 + idle2 + iowait2 + irq2 + softirq2;

    long long total_diff = Total2 - Total1;
    long long idle_diff = (idle2 + iowait2) - (idle1 + iowait1);

    cpu_usage = ((total_diff - idle_diff) * 100.0) / total_diff;

    if(cpu_usage > CPU_LIMIT)
    {
        printf("⚠ High CPU Usage!\n");
    }

    return cpu_usage;
}