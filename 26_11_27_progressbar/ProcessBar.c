#include "./ProcessBar.h"

const int LONG = 101;
const char STYLE = '=';

void version_1()
{
	char* signs = "\\|*-/";
	char buffer[LONG];
	memset(buffer, 0, LONG);
	int len = strlen(signs);

	int cnt = 0;
	while(cnt < LONG)
	{
		printf("[%-100s][%d%%][%c]\r", buffer, cnt, signs[cnt%len]);
		fflush(stdout);
	    buffer[cnt] = STYLE;
		cnt++;
		usleep(50000);
	}
	printf("\n");
}


void flushProcess(int totalnum, int curnum)
{
	char* signs = "\\|*-/";
	char buffer[LONG];
	memset(buffer, 0, LONG);
	int len = strlen(signs);

	int cnt = 0;
	float curproc = (float)curnum / totalnum * 100;
	while(cnt <= curproc)
	{
		buffer[cnt] = STYLE;
		cnt++;
	}
	printf("[%-100s][%f%%][%c]\r", buffer, curproc, signs[cnt%len]);
	fflush(stdout); 
}