#include <stdio.h>
#include <string.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

// int main()
// {
//     umask(0);
//     int fd = open("myfile", O_WRONLY | O_CREAT, 0644);
//     if(fd < 0){
//         perror("open");
//         return 1;
//     }

//     const char *msg = "hello bit!\n";
//     int count = 5;
//     int len = strlen(msg);
//     while(count--){
//         write(fd, msg, len);
//     }

//     close(fd);

//     return 0;
// }

// int main()
// {
//     umask(0);
//     int fd = open("testIO.c", O_RDONLY);
//     if(fd < 0){
//         perror("open");
//         return 1;
//     }

//     char buf[1024];
//     int count = 0;
//     while(1){
//         int n = read(fd, buf, sizeof(buf) - 1);
//         if(n > 0){
//             buf[n] = 0;
//             printf("%s: %d", buf, n);
//         }else {
//             break;
//         }
//     }
//     printf("\n");
//     close(fd);

//     return 0;
// }

// int main()
// {
//     char buf[1024];
//     while(1)
//     {
//         ssize_t s = read(0, buf, sizeof(buf)-1);
//         if(s > 0){
//             buf[s] = 0;
//             write(1, buf, strlen(buf));
//             write(2, buf, strlen(buf));
//         }
//         else if(s == 0) break;
//         else {
//             perror("write");
//             break;
//         }
//     }
    
//     return 0;
// }

// 手动重定向
// int main()
// {
//     close(1);
//     int fd = open("myfile", O_WRONLY | O_CREAT, 0644);

//     printf("fd: %d\n", fd);

//     return 0;
// }

// int main()
// {
//     int fd = open("./log", O_CREAT | O_RDWR);
//     if(fd < 0){
//         perror("open");
//         return 1;
//     }
//     // close(1);
//     dup2(fd, 1);
//     while(1){
//         char buf[24];
//         ssize_t s = read(0, buf, sizeof(buf)-1);
//         if(s < 0){
//             perror("read");
//             break;
//         }
//         buf[s] = 0;
//         printf("%s", buf);
//         fflush(stdout);
//     }
//     return 0;
// }

