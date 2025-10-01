#pragma once

#include <iostream>
#include <string>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/time.h>
#include <sys/resource.h>
#include "../comm/log.hpp"
#include "../comm/util.hpp"

namespace ns_runner
{
    using namespace ns_log;
    using namespace ns_util;
    class Runner
    {  
        private:

        static void SetProcessLimit(int cpu_limit,int mem_limit)
        {
            struct rlimit cpur;
            cpur.rlim_cur = cpu_limit;
            cpur.rlim_max = cpur.rlim_cur + 1;//降低硬上限,避免用户的非法行为:不具备相应权限的进程,只能降低,不能再提升:使用1s进行缓冲
            // cpur.rlim_max = RLIM_INFINITY;
            setrlimit(RLIMIT_CPU,&cpur);

            struct rlimit memr;
            memr.rlim_cur = mem_limit * 1024;
            memr.rlim_max = memr.rlim_cur + 1;//1byte用于缓冲
            // memr.rlim_max = RLIM_INFINITY;
            setrlimit(RLIMIT_AS,&memr);            
        }

        public:
        Runner()
        {}
        ~Runner()
        {}

        /***************
        * 该函数的返回值：
        * < 0,表示函数内部逻辑出错；
        * ==0表示可执行程序正常运行；
        * > 0表示可执行程序被信号异常终止

        * cpu_limit:s为单位
        * mem_limit:kb为单位
        *****************/
        static int Run(const std::string &file_name,std::string& IO_Input,std::string& IO_Output,const std::string& mode,int cpu_limit,int mem_limit)
        {
            /*
            程序运行结果：
            1. 代码跑完，结果正确
            2. 代码跑完，结果不正确
            3. 代码没跑完,无法正常运行
            Run模块需要考虑代码跑完情况下，结果正确与否吗？
            不需要，也无法完成：本质判断正确与否，是与正确答案进行比对的
            但是是否正常运行完毕：Run是要关心

            Run模块设计注意点：
            1. 可执行程序是谁
            2. 标准输入
            3. 标准输出：运行结果
            4. 标准错误：运行时相关错误信息
            */
           std::string file_exe = PathUtil::Exe(file_name);
           std::string _stdin;
           if(mode == "IO")
                _stdin = IO_Input;
           else
                _stdin = PathUtil::Stdin(file_name);
           std::string _stdout = PathUtil::Stdout(file_name);
           std::string _stderr = PathUtil::Stderr(file_name);
  
           umask(0);
           //打开相应三个文件
           int _stdin_fd = open(_stdin.c_str(),O_CREAT | O_RDONLY,0644);
           int _stdout_fd = open(_stdout.c_str(),O_CREAT | O_WRONLY,0644);
           int _stderr_fd = open(_stderr.c_str(),O_CREAT | O_WRONLY,0644);


           if(_stdin_fd < 0 || _stdout_fd < 0 || _stderr_fd < 0)
           {
                LOG(LogLevel::ERROR) << "运行时,打开stdin,stdout,stderr中出现错误";
                return -1;
           }
           
           pid_t pid = fork();
           if(pid < 0)
           {
                LOG(LogLevel::ERROR) << "运行时创建子进程失败";
                close(_stdin_fd);
                close(_stdout_fd);
                close(_stderr_fd);
                return -2;
           }
           else if(pid == 0)
           {
                //子进程
                dup2(_stdin_fd,0);
                // int x;
                // while(std::cin >> x)
                // {
                //     std::cout << x << std::endl;
                // }
                dup2(_stdout_fd,1);                
                dup2(_stderr_fd,2);
                SetProcessLimit(cpu_limit,mem_limit);
                execl(file_exe.c_str(),file_exe.c_str(),nullptr);
                LOG(LogLevel::ERROR) << "运行时进程替换错误";
                return -3;
            }
           else
           {
                //父进程关闭不需要的子进程的file_fd
                close(_stdin_fd);
                close(_stdout_fd);
                close(_stderr_fd);
                int status = 0;
                waitpid(pid,&status,0);
                LOG(LogLevel::INFO) << "正常启动运行可执行程序";
                // std::cout << ((status >> 8) & 0xFF) << std::endl; 
                return status & 0x7F;//status低16位中的高8位存储返回值，低8位中的最高位表示是否core dump,剩下的7位表示退出信号：0表示正常退出
           }
        }
    };
}