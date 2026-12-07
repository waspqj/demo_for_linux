#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include <sys/wait.h>
#include <sys/types.h>

#include <vector>

// int main()
// {
// 	printf("hello"); // 不打印
// 	volatile int a = 1;
// 	_exit(0);
// }
// int main()
// {
// 	printf("hello");
// 	volatile int a = 1; // 不加这个就不打印，是应为编译器的优化
// 	return 0;		// 最后会调用exit 
// }
// int main()
// {
// 	printf("hello");
// 	volatile int a = 1;
// 	exit(0);		// 会刷新缓冲区
// }

// 了解 status
// int main()
// {
// 	pid_t pid = fork();
// 	if(pid == -1)
// 		perror("fork"), exit(1);

// 	if(pid == 0)// child
// 	{
// 		sleep(20);
// 		exit(10);
// 	}
// 	else// farther
// 	{
// 		printf("%d\n", pid);
// 		int status;
// 		int ret = wait(&status);			//     0~6位
// 		if(ret > 0 && (status & 0X7F) == 0) // 终止信号在前7位，为0即正常退出
// 		{	// 打印退出码，（8~15位）   第7位是coredump标志位
// 			printf("exit normally, exit code: %d\n", (status>>8)&0XFF);
// 		}
// 		else if(ret > 0)
// 		{	// 打印终止信号
// 			printf("abnormal signal, sig code: %d\n", status&0X7F);
// 			// printf("abnormal signal, sig code: %d\n", WIFSIGNALED(status));
// 		}
// 	}
// 	return 0;
// }

// 用waitpid实现阻塞与非阻塞等待

int main()
{
	pid_t pid = fork();
	if(pid == -1) // fork error
		perror("fork"), exit(1);
	else if(pid == 0) // child
	{
		printf("child's pid: %d \n", getpid());
		sleep(20);
		exit(258);
	}
	else{ // farther
		int status = 0;
		printf("wait for ""%d"" returned.\n", pid);
		pid_t ret = waitpid(pid, &status, 0); // 阻塞等待
		if(ret == -1)
			printf("wait child error: %s\n", strerror(errno)), exit(1);
		else if(ret == pid && WIFEXITED(status))
			printf("child exit normally, return code: %d.\n", WEXITSTATUS(status));
		else if(ret == pid && WIFSIGNALED(status))
			printf("abnormal signal, sig code:%d.\n", WTERMSIG(status));
			// printf("abnormal signal, sig code:%d.\n", status&0X7F);
			// printf("abnormal signal, sig code:%d.\n", WIFSIGNALED(status));// 这个是判断sig中断的
	}
	return 0;
}

// typedef void (*handler_t)();
// std::vector<handler_t> handlers;

// void fun_one(){printf("first task\n"); usleep(2000);}
// void fun_two(){printf("second task\n"); usleep(2000);}

// void load()
// {
//     handlers.push_back(fun_one);
//     handlers.push_back(fun_two);
// }
// void handler(){
//     if(handlers.empty())
//         load();
//     for(auto iter : handlers)
//         iter();
// }

// int main()
// {
//     pid_t pid = fork();
//     if(pid < 0)
//         perror("fork"), exit(1);
//     else if(pid == 0) // child
//     {
//         printf("child's pid: %d \n", getpid());
// 		sleep(5);
// 		exit(1);
//     }
//     else // farther
//     {
//         int status = 0;
//         pid_t ret = 0;
//         do{
//             ret = waitpid(-1, &status, WNOHANG); // 非阻塞等待
//             if(ret == 0)
//                 printf("child running\n");
//             handler();
//         } while(ret == 0);

//         if(ret == -1)
//             printf("wait child error: %s\n", strerror(errno)), exit(1);
//         else if(ret == pid && WIFEXITED(status))
//             printf("child exit normally, return code: %d.\n", WEXITSTATUS(status));
//         else
//             printf("abnormal signal, sig code:%d.\n", status&0X7F);
//     }
// }