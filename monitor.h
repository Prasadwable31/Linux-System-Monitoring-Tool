#ifndef FUNCTIONS_H
#define FUNCTIONS_H

void helper(long long *user, long long *nice, long long *system,
            long long *idle, long long *iowait, long long *irq,
            long long *softirq);
float cpu_usgae();

void helpermemory(long long *total, long long *used);
float memoryinfo();

void GetMemory(char *, long long *mem);
void processinfo();

#endif