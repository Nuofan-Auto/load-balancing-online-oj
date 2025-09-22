#include "compile_run.hpp"
#include "../comm/httplib.h"
#include "../comm/log.hpp"
using namespace ns_compile_run;
using namespace ns_log;
using namespace httplib;
// int main()
// {
//     std::string in_json;
//     std::string out_json;
//     Json::Value in_value;
//     in_value["code"] = R"(#include<iostream>
//     int main()
//     {
//         std::cout << "hello world";
//     })";
//     in_value["input"] = "";
//     in_value["cpu_limit"] = 1;
//     in_value["mem_limit"] = 1024 * 20;
//     Json::StyledWriter writer;
//     in_json = writer.write(in_value);
//     // CompileRun::Start();
//     std::cout << in_json << std::endl;

//     CompileRun::Start(in_json,out_json);
//     std::cout << out_json << std::endl;
//     return 0;
// }

void Usage()
{
    std::cout << "Usage:./test port" << std::endl;
}
int main(int argc,char* argv[])
{
    EnableConsoleLogStrategy();
    if(argc != 2)
    {
        Usage();
        return 0;
    }    
    Server svr;

    // svr.Get("/hello",[](const Request &req,Response &resp){std::cout << "hello" << std::endl;resp.set_content("hello httplib,你好 httplib!","text/plain;charset=utf-8");});
    svr.Post("/compile_and_run",[](const Request &req,Response &resp){
        //请求中的正文部分就是用户传递的json串内容
        std::string in_json = req.body;
        std::string out_json;
        if(in_json.size())
        {
            // std::cout << "编译运行" << std::endl;
            CompileRun::Start(in_json,out_json);
            //要传递回去的内容正是out_json
            resp.set_content(out_json,"application/json;charset=utf-8");
        }
    });
    svr.listen("0.0.0.0",std::stoi(argv[1]));
    return 0;
}