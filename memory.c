#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>
#include<string.h>
#include "monitor.h"

#define MEM_LIMIT 75
#define BUFFER_SIZE 4096

void helpermemory(long long *total, long long *used)
{
    long long memTotal = 0, memFree = 0, buffers = 0, cached = 0;
    int fd = 0;
    char Buffer[BUFFER_SIZE];

    memset(Buffer, '\0', BUFFER_SIZE);

    fd = open("/proc/meminfo", O_RDONLY);

    if(fd == -1)
    {
        printf("Unable to open System file\n");
        return;
    }

    int bytes = read(fd, Buffer, BUFFER_SIZE - 1);
    Buffer[bytes] = '\0';

    char *line = strtok(Buffer, "\n");

    while(line != NULL)
    {
        if(sscanf(line, "MemTotal: %lld kB", &memTotal) == 1) {}
        else if(sscanf(line, "MemFree: %lld kB", &memFree) == 1) {}
        else if(sscanf(line, "Buffers: %lld kB", &buffers) == 1){}
        else if(sscanf(line, "Cached: %lld kB", &cached) == 1) {}

        line = strtok(NULL, "\n");
    }

    *total = memTotal;
    *used = memTotal - memFree - buffers - cached;

    close(fd);
}

float memoryinfo()
{
    long long total = 0, used = 0;

    helpermemory(&total, &used);

    float mem_usage = (used * 100.0) / total;

    if(mem_usage > MEM_LIMIT)
    {
        printf("⚠ High Memory Usage!\n");
    }

    return mem_usage;
}