#include <iostream>
#include "../comm/httplib.h"
#include "oj_control.hpp"
using namespace httplib;
using namespace ns_control;
int main()
{
    //用户请求服务的路由功能:用户的请求不同，返回不同的内容
    Server svr;
    Control ctl;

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
    });

    //用户获取特定题目
    // /question/100--正则匹配
    // R"()" 原生字符串
    svr.Get(R"(/question/(\d+))",[&ctl](const Request &req,Response &resp){
        std::string res;
        std::string number = req.matches[1];
        std::cout << number << std::endl;
        ctl.OneQuestion(res,number);
        resp.set_content(res,"text/html;charset=utf-8");
    });

    //用户提交代码，使用我们的判题功能(1. 每道题的测试用例 2. compile_and_run)
    svr.Get(R"(/judge/(\d+))",[](const Request &req,Response &resp){
        std::string number = req.matches[1];
        resp.set_content("这是指定一道题的判题功能:" + number,"text/plain;charset=utf-8");
    });
    svr.listen("0.0.0.0",8080);
    return 0;
}
