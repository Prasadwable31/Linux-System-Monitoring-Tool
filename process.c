#include<stdio.h>
#include<dirent.h>
#include<unistd.h>
#include<fcntl.h>
#include<string.h>
#include <ctype.h>
#include "monitor.h"

typedef struct process
{
    char pid[16];
    char name[100];
    long long mem;
} PROCESS;

void GetMemory(char *Pid, long long *mem)
{
    int fd = 0;
    char path[256];
    char Buffer[2048];

    snprintf(path, sizeof(path), "/proc/%s/status", Pid);

    fd = open(path, O_RDONLY);
    if(fd == -1)
    {
        *mem = 0;
        return;
    }

    int bytes = read(fd, Buffer, sizeof(Buffer)-1);
    close(fd);

    if(bytes <= 0)
    {
        *mem = 0;
        return;
    }

    Buffer[bytes] = '\0';

    char *line = strtok(Buffer, "\n");

    while(line != NULL)
    {
        if(sscanf(line, "VmRSS: %lld kB", mem) == 1)
        {
            return;
        }
        line = strtok(NULL, "\n");
    }

    *mem = 0;
}

void processinfo()
{
    DIR* dp = NULL;
    struct dirent *obj;
    
    char path[256];
    int bytes = 0;
    PROCESS arr[1000];
    int iCount = 0;

    dp = opendir("/proc");

    if(dp == NULL)
    {
        printf("Unable to open /proc\n");
        return;
    }

    while((obj = readdir(dp)) != NULL)
    {
        if(isdigit(obj->d_name[0]))
        {
            // Store PID
            strcpy(arr[iCount].pid, obj->d_name);

            // Get name
            snprintf(path, sizeof(path), "/proc/%s/comm", obj->d_name);             // comm = Process Name
            
            int fd = open(path, O_RDONLY);
            if(fd == -1)
            {
                continue;
            }

            bytes = read(fd, arr[iCount].name, sizeof(arr[iCount].name)-1);
            close(fd);

            if(bytes <= 0)
                continue;

            arr[iCount].name[bytes] = '\0';

            if(arr[iCount].name[bytes - 1] == '\n')
            {
                arr[iCount].name[bytes - 1] = '\0';
            }

            // Get memory
            GetMemory(obj->d_name, &arr[iCount].mem);

            iCount++;

            if(iCount >= 1000)
                break;
        }
    }

    closedir(dp);

    // sort (descending memory)
    for(int i = 0; i < iCount - 1; i++)
    {
        for(int j = 0; j < iCount - i - 1; j++)
        {
            if(arr[j].mem < arr[j+1].mem)
            {
                PROCESS temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
    
    printf("\n\n%-6s %-30s %-10s\n", "PID", "NAME", "MEMORY(MB)");
    printf("-------------------------------------------------------------\n");

    int limit = (iCount < 10) ? iCount : 10;

    for(int i = 0; i < limit; i++)
    {
        printf("%-6s %-30s %-10lld\n",
               arr[i].pid,
               arr[i].name,
               arr[i].mem / 1024);
    }
}