#include <stdio.h>
#include <string.h>


// int main()
// {
//     // FILE* fp = fopen("file", "w");
//     // if(!fp)
//     // {
//     //     printf("fopen error!\n");
//     // }

//     const char *msg = "hello waspqj!\n";
//     // int count = 5;
//     // while(count--)
//     // {
//     //     fwrite(msg, strlen(msg), 1, fp);
//     // }
//     // fclose(fp);

//     FILE *fp = fopen("file", "r");
//     if(!fp){
//         printf("fopen error!\n");
//         return 1;
//     }

//     char buf[1024];
//     while(1){
//         size_t n = fread(buf, 1, strlen(msg), fp);
//         if(n > 0){
//             buf[n] = 0;
//             printf("%s", buf);
//         }
//         if(feof(fp)){
//             printf("read over 了");
//             break;
//         } 
//         if(ferror(fp)){
//             perror("fread");
//             break;
//         }
//     }
//     return 0;
// }


// // cat 实现
// int main(int argc, char* argv[])
// {
//     if(argc != 2){
//         printf("argv error!\n");
//         return 1;
//     }
//     FILE *fp = fopen(argv[1], "r");
//     if(!fp)
//     {
//         perror("fopen");
//         return 2;
//     }
//     char buf[1024];
//     while(1)
//     {
//         int n = fread(buf, 1, strlen(buf), fp);
//         if(n > 0){
//             buf[n] = 0;
//             printf("%s", buf);
//         }
//         if(feof(fp)) break;
//         if(ferror(fp)){
//             perror("fread");
//             break;
//         }
//     }
//     return 0;
// }

extern FILE *stdin, *stdout, *stderr;

int main()
{
    // 输出到显示屏的方式
    const char *msg = "lllllll yyyydasdfjjjjjjjjjjjjjjjjjjjjjjjjjjjjj\n";
    fwrite(msg, 1, strlen(msg), stdout);
    printf("%s", msg);
    fprintf(stdout, "%s", msg);
}