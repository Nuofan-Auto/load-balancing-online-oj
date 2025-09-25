#include <iostream>
#include <signal.h>
#include "../comm/log.hpp"
#include "../comm/httplib.h"
#include "oj_control.hpp"
using namespace httplib;
using namespace ns_control;
using namespace ns_log;


static Control* pctl; 
void Recovery(int signo)
{
    pctl->RecoverAllMachines();
}

void Usage()
{
    std::cout << "Usage: " << "./oj_server " << "port" << std::endl;
}
int main(int argc,char* argv[])
{
    if(argc != 2)
    {
        Usage();
        return -1;
    }
    EnableConsoleLogStrategy();//启动日志,默认向显示器输出
    signal(SIGINT,Recovery);
    
    Server svr;
    Control ctl;
    pctl = &ctl;
    
    //用户请求服务的路由功能:用户的请求不同，返回不同的内容
    
    //用户获取首页
    svr.Get("/",[&ctl](const Request &req,Response &resp){
    std::string res;
    ctl.HomePage(res);
    //res中为相应的html内容
    resp.set_content(res,"text/html;charset=utf-8");
    });
    //用户获取题目列表
    svr.Get("/all_questions",[&ctl](const Request &req,Response &resp){
        std::string res;
        ctl.AllQuestions(res);
        //res中为相应的html内容
        resp.set_content(res,"text/html;charset=utf-8");
        resp.status = 200;
    });

    //用户获取特定题目
    // /question/100--正则匹配
    // R"()" 原生字符串
    svr.Get(R"(/question/(\d+))",[&ctl](const Request &req,Response &resp){
        std::string res;
        std::string number = req.matches[1];
        ctl.OneQuestion(res,number);
        resp.set_content(res,"text/html;charset=utf-8");
        resp.status = 200;
    });

    //用户提交代码，使用我们的判题功能(1. 每道题的测试用例 2. compile_and_run)
    svr.Post(R"(/judge/(\d+))",[&ctl](const Request &req,Response &resp){

        std::string number = req.matches[1];
        std::string res;
        ctl.Judge(number,req.body,res);
        resp.set_content(res,"application/json;charset=utf-8");
        resp.status = 201;
    });
    svr.listen("0.0.0.0",std::stoi(argv[1]));
    return 0;
}
