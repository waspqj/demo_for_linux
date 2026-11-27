#include "ProcessBar.h"

int main()
{
    // version_1();
    int sum = 50123;
    int cur = 0;
    while(cur < sum)
    {
        flushProcess(sum, cur);
        cur += 500;
        usleep(50000);
    }
    printf("\n");
    return 0;
}