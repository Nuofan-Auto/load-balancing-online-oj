#include <seccomp.h>
#include <iostream>
#include <cstdio>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/ptrace.h>
#include <sys/user.h>
#include <sys/wait.h>
#include "../comm/log.hpp"

namespace ns_sandbox
{
    using namespace ns_log;
    void Die(const std::string &msg)
    {
        LOG(LogLevel::ERROR) << msg;
        raise(SIGKILL);
    }
    //    static void SetProcessLimit(int cpu_limit,int mem_limit)
    //    {
    //        struct rlimit cpur;
    //        cpur.rlim_cur = cpu_limit;
    //        cpur.rlim_max = cpur.rlim_cur + 1;//降低硬上限,避免用户的非法行为:不具备相应权限的进程,只能降低,不能再提升:使用1s进行缓冲
    //        // cpur.rlim_max = RLIM_INFINITY;
    //        setrlimit(RLIMIT_CPU,&cpur);

    //        struct rlimit memr;
    //        memr.rlim_cur = mem_limit * 1024;
    //        memr.rlim_max = memr.rlim_cur + 1;//1byte用于缓冲
    //        // memr.rlim_max = RLIM_INFINITY;
    //        setrlimit(RLIMIT_AS,&memr);
    //    }

    void SetProcessLimit(int cpu_limit, int mem_limit)
    {
        // 限制:CPU,AS,CORE,FILE_SIZE
        struct rlimit rs;
        rs.rlim_cur = rs.rlim_max = cpu_limit; // s为单位
        setrlimit(RLIMIT_CPU, &rs);

        rs.rlim_cur = rs.rlim_max = mem_limit << 10; // 传入的mem_limit以kb为单位,扩展为MB
        setrlimit(RLIMIT_AS, &rs);

        rs.rlim_cur = rs.rlim_max = 0; // 禁止core_dump行为
        setrlimit(RLIMIT_CORE, &rs);

        rs.rlim_cur = rs.rlim_max = 1024 << 20; // 默认规定文件大小不超过1MB
        setrlimit(RLIMIT_FSIZE, &rs);
    }

    // 这种filter写法导致自身无法进程替换
    //  bool Filter()
    //  {
    //      //通过seccomp过滤相关系统调用

    //     //1.初始化seccmp,默认杀死所有系统调用
    //     scmp_filter_ctx ctx = seccomp_init(SCMP_ACT_KILL);
    //     if(!ctx)
    //         return Die("seccomp_init");
    //     //2.白名单:允许程序正常运行的必备系统调用,规范用户行为
    //     // int allow[] = {SCMP_SYS(read),SCMP_SYS(write),SCMP_SYS(exit_group),SCMP_SYS(exit)};
    //     int allow[] = {
    //     /* 生存必备 */
    //     SCMP_SYS(exit), SCMP_SYS(exit_group),
    //     SCMP_SYS(brk),                      // 堆
    //     SCMP_SYS(mmap), SCMP_SYS(munmap),
    //     SCMP_SYS(mprotect),                 // TLS / RELRO
    //     SCMP_SYS(arch_prctl),               // 设 FS 段
    //     SCMP_SYS(set_tid_address),          // 线程清理
    //     SCMP_SYS(access),
    //     SCMP_SYS(openat),
    //     SCMP_SYS(fstat),                    //查看文件的元信息
    //     SCMP_SYS(mprotect),

    //     /* 只做 IO */
    //     SCMP_SYS(pread64),
    //     SCMP_SYS(read),                     // fd 0
    //     SCMP_SYS(write),                    // fd 1,2

    //     /* 静态链接也会调一次，取页大小 */
    //     SCMP_SYS(sysinfo)                   // 仅 _start 里一次，可换 SCMP_SYS(clock_gettime)
    //     };
    //     for(int sys : allow)
    //         if(seccomp_rule_add(ctx,SCMP_ACT_ALLOW,sys,0) < 0)
    //              return Die("seccomp_rule_add");
    //     //3.限制read/write的行为
    //     seccomp_rule_add(ctx, SCMP_ACT_ALLOW, SCMP_SYS(read), 1,
    //              SCMP_A0(SCMP_CMP_EQ, 0));   //只有0可以
    //     seccomp_rule_add(ctx, SCMP_ACT_ALLOW, SCMP_SYS(write), 1,
    //              SCMP_A0(SCMP_CMP_LE, 2));   // 0,1,2 都放行，但 0 实际不会写
    //     //4.用户到内核
    //     if(seccomp_load(ctx) < 0)
    //         return Die("seccomp_load");
    //     //5.成功写到内核后,释放空间
    //     seccomp_release(ctx);
    //     return true;
    // }

    int run_tracer(const std::string &file_exe)
    {
        pid_t child_pid = fork();
        if(child_pid < 0)
            Die("fork failed");
        if (child_pid == 0)
        {
            // 第一部分:过滤设置部分
            // 1. 设置一个 seccomp 过滤器，它会拦截 execve 并通知追踪者
            scmp_filter_ctx ctx = seccomp_init(SCMP_ACT_ALLOW); // 默认杀死所有
            if (!ctx)
                Die("seccomp_init failed");
            // 2.白名单:允许程序正常运行的必备系统调用,规范用户行为
            // int allow[] = {
            //     /* 生存必备 */
            //     SCMP_SYS(exit), SCMP_SYS(exit_group),
            //     SCMP_SYS(brk), // 堆
            //     SCMP_SYS(mmap), SCMP_SYS(munmap),
            //     SCMP_SYS(mprotect),        // TLS / RELRO
            //     SCMP_SYS(arch_prctl),      // 设 FS 段
            //     SCMP_SYS(set_tid_address), // 线程清理
            //     SCMP_SYS(access),
            //     SCMP_SYS(openat),
            //     SCMP_SYS(fstat), // 查看文件的元信息
            //     SCMP_SYS(mprotect),

            //     /* 只做 IO */
            //     SCMP_SYS(pread64),
            //     SCMP_SYS(read),  // fd 0
            //     SCMP_SYS(write), // fd 1,2
            //     SCMP_SYS(lseek),
            //     SCMP_SYS(close),

            //     /* 静态链接也会调一次，取页大小 */
            //     SCMP_SYS(sysinfo) // 仅 _start 里一次，可换 SCMP_SYS(clock_gettime)
            // };
            // for (int sys : allow)
            //     if (seccomp_rule_add(ctx, SCMP_ACT_ALLOW, sys, 0) < 0)
            //         Die("seccomp_rule_add failed");

            //2. 黑名单策略
            if (seccomp_rule_add(ctx, SCMP_ACT_TRACE(0), SCMP_SYS(execve), 0) < 0)
                Die("seccomp_rule_add execve failed");


            // 3.限制read/write的行为
            seccomp_rule_add(ctx, SCMP_ACT_ALLOW, SCMP_SYS(read), 1,
                             SCMP_A0(SCMP_CMP_EQ, 0)); // 只有0可以
            seccomp_rule_add(ctx, SCMP_ACT_ALLOW, SCMP_SYS(write), 1,
                             SCMP_A0(SCMP_CMP_LE, 2)); // 0,1,2 都放行，但 0 实际不会写

            // 允许父进程(Tracer)来追踪自己
            ptrace(PTRACE_TRACEME, 0, NULL, NULL);
            
            // 5.将过滤器从用户写入到内核中
            if (seccomp_load(ctx) < 0)
                Die("seccomp_load failed");
            
            seccomp_release(ctx);
            LOG(LogLevel::DEBUG) << file_exe;
            char* file_path = (char*)file_exe.c_str();
            char* const argv[] = {file_path,nullptr};
            LOG(LogLevel::DEBUG) << file_path;
            execv(file_exe.c_str(), argv);
            Die("execve failed");
        }

        // 第二部分:追踪部分
        // --- 父进程 (Tracer) ---
        int status = 0;
        bool first_execve_done = false;

        // 3. 等待子进程的第一次暂停
        waitpid(child_pid, &status, 0);
        LOG(LogLevel::DEBUG) << "等待子进程第一次暂停成功" << child_pid;
        if ((status & 0x7f) == SIGKILL || (status & 0x7f) == SIGSYS)
            return status;
        
        // 是 execv 的 SIGTRAP
        first_execve_done = true;
        // 4. 设置 PTRACE 选项，使其能清晰地报告 seccomp 事件
        if (ptrace(PTRACE_SETOPTIONS, child_pid, 0, PTRACE_O_TRACESECCOMP) < 0)
            Die("ptrace failed");
        // 让子进程继续运行
        ptrace(PTRACE_CONT, child_pid, NULL, NULL);
        LOG(LogLevel::DEBUG) << "让子进程继续运行成功";
        // 5. 进入主监控循环
        while (true)
        {
            waitpid(child_pid, &status, 0);

            // 如果子进程正常或因信号退出，则跳出循环
            if (WIFEXITED(status) || status != SIGTRAP)
            {
                LOG(LogLevel::DEBUG) << "非seccomp事件,直接返回跳出循环";
                return status;
            }

            // 检查是否是 seccomp 事件
            // if (status >> 8 == (SIGTRAP | PTRACE_EVENT_SECCOMP << 8))
            if(status == SIGTRAP)
            {
                LOG(LogLevel::DEBUG) << "进入seccomp事件";
                // 获取触发事件的系统调用号
                struct user_regs_struct regs;
                ptrace(PTRACE_GETREGS, child_pid, 0, &regs);
                long syscall_num = regs.orig_rax;

                if (syscall_num == __NR_execve)
                {
                    if (!first_execve_done)
                    {
                        // 这是第一次，是合法的！允许它。
                        first_execve_done = true;
                    }
                    else
                    {
                        // 这是后续的 execve，非法！杀死子进程。
                        kill(child_pid, SIGSYS);
                        break;
                    }
                }
                else
                {
                    // 其他被 seccomp 追踪的系统调用
                    kill(child_pid, SIGSYS);
                    break;
                }
            }

            // 让子进程继续运行
            ptrace(PTRACE_CONT, child_pid, NULL, NULL);
        }
        waitpid(child_pid, &status, 0);
        LOG(LogLevel::DEBUG) << "tracer模块等待子进程成功";
        return status;
    }
}
