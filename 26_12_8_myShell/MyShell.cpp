// ''' 模拟shell，解析执行命令 '''

#include <iostream>
#include <string>
#include <string.h>

#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

using namespace std;

const int basesize = 1024;
const int argvnum = 64;
const int envnum = 64;

class mySell{
private:
    // 命令行参数列表
    char *gargv[argvnum];
    int gargc = 0;
    
    // 系统环境变量
    char *genv[envnum];
    int genc = 0;
    // 全局变量 
    int lastcode = 0; //return code?
    // shell的工作路径
    char pwd[basesize];
    char pwdenv[basesize];

public:
    mySell()
    {
        InitEnv();
        char command_buffer[basesize];
        while(1)
        {
            // print 命令行提示符
            PrintCmdLine();
            // 获取用户命令     
            if(!GetCmdLine(command_buffer, basesize))
                continue; // 命令行获取失败跳过过程
            // 命令行解析
            ParseCmdLine(command_buffer, strlen(command_buffer));
            
            // 判断是否内建命令
            if(CheckAndExecBuiltCommand())
                continue;
            // 执行命令
            ExecuteCmd();
        }
    }
    ~mySell(){}
    void InitEnv()
    {
        extern char **environ;
        int i = 0;
        while(environ[i])
        {
            genv[i] = (char*)malloc(strlen(environ[i]) + 1);
            strncpy(genv[i], environ[i], strlen(environ[i]) + 1);
            i++;
        }
        genv[i] = nullptr;
        genc = i;
    }
    void AddEnv(const char *item)
    {
        genv[genc] = (char*)malloc(strlen(item) + 1);
        strncpy(genv[genc], item, strlen(item)+1);
        genv[++genc] = nullptr;
    }

    string GetUserName()
    {
        string name = getenv("USER");
        return name.empty() ? "None" : name;
    }
    string GetHostName()
    {
        const char* name = getenv("HOSTNAME");
        return name ? string(name) : string("localhost");
    }
    string GetPwd()
    {
        if(nullptr == getcwd(pwd, sizeof(pwd))) return "None";
        snprintf(pwdenv, sizeof(pwdenv)+5, "PWD=%s", pwd);
        putenv(pwdenv);
        return pwd;
    }
    string LastDir()
    {
        string curr = GetPwd();
        if(curr == "/" || curr == "None") return curr;
        // 找lastdir
        size_t pos = curr.rfind("/");
        if(pos == std::string::npos) return curr;
        return curr.substr(pos+1);
    }

    string MakeCmdLine()
    {
        // [waspqj@waspqj-host:{dir}]$
        char command_line[basesize];
        snprintf(command_line, basesize, "[%s@%s:%s]$ ",\
        GetUserName().c_str(), GetHostName().c_str(), LastDir().c_str());
        return command_line; 
    }
    // print 命令行提示符
    void PrintCmdLine()
    {
        printf("%s", MakeCmdLine().c_str());
        fflush(stdout);
    }
    // 获取用户命令
    bool GetCmdLine(char cmd_buf[], int size)
    {
        // 用户输入一个完整命令行，belike：
        // ‘ls -a -l -n’
        if(fgets(cmd_buf, size, stdin) == nullptr)
            return false;
        
        // fgets 会读取换行，处理一下
        int len = strlen(cmd_buf);
        if(len > 0 && cmd_buf[len-1] == '\n')
            cmd_buf[len-1] = '\0';
        // 输入为空 | 只是 \n
        if(strlen(cmd_buf) == 0) return false;
        return true;
    }
    // 命令行解析
    void ParseCmdLine(char cmd_buf[], int len)
    {
        // clear一下命令行参数列表
        memset(gargv, 0, sizeof(gargv));
        gargc = 0;
        //解析 ‘ls -a -l -n’，分隔符‘ ’
        const char *sep = " ";
        gargv[gargc++] = strtok(cmd_buf, sep);
        while(gargv[gargc++] = strtok(nullptr, sep));
        gargc--;
    }
    // 执行命令
    bool ExecuteCmd()
    {
        // fork + exec
        // 子进程
        pid_t id = fork();
        if(id < 0) {
            perror("fork");
            return false;
        }
        if(id == 0){ // child
            // execvpe
            execvpe(gargv[0], gargv, genv);
            // 失败返回，退出shell
            exit(1);
        }
        // father
        int status = 0;
        pid_t rid = waitpid(id, &status, 0);
        if(rid > 0){
            if(WIFEXITED(status)) // 成功退出
                lastcode = WEXITSTATUS(status); // 获取退出码
            else    
                lastcode = 100; 
            return true;
        }
        return false;
    }
    bool CheckAndExecBuiltCommand()
    {
        if(strcmp(gargv[0], "cd") == 0){
            if(gargc == 2){
                chdir(gargv[1]); // 修改工作路径
                lastcode = 0;
            }else{
                lastcode = 1;
            }
            return true;
        }
        else if(strcmp(gargv[0], "export") == 0){
            if(gargc == 2){
                AddEnv(gargv[1]);
                lastcode = 0;
            }else{
                lastcode = 1;
            }
            return true;
        }
        else if(strcmp(gargv[0], "env") == 0){
            for(int i = 0; i  < genc; ++i)
                printf("%s\n", genv[i]);
            lastcode = 0;
            return true;
        }
        else if(strcmp(gargv[0], "echo") == 0){
            if(gargc == 2){
                // echo $? / echo $PATH / echo hello
                if(gargv[1][0] == '$'){
                    if(gargv[1][1] == '?'){
                        printf("%d\n", lastcode);
                        lastcode = 0;
                    }
                }
                else{
                    printf("%s\n", gargv[1]);
                    lastcode = 0;
                }
            }
            else{
                lastcode = 3;
            }
            return true;
        }
        return false;
    }

};

int main()
{
    mySell shell;
    return 0;
}