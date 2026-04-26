#include<stdio.h>
#include "monitor.h"

int main()
{
    printf("\033[H\033[J");  // clear

    while(1)
    {
        printf("\033[H");   // no flicker

        printf("=================== SYSTEM MONITOR ===================\n\n");

        float cpu = cpu_usgae();
        float mem = memoryinfo();
    
        printf("     [CPU Usage: %.2f%%]\t   ", cpu);
        printf("[Memory Usage: %.2f%%]\n", mem);


        processinfo();

        printf("\n====================================================\n");

        sleep(1);
    }

    return 0;
}
