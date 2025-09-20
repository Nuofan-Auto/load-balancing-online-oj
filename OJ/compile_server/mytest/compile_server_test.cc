#include "../compile_run.hpp"

using namespace ns_compile_run;
int main()
{
    std::string in_json;
    std::string out_json;
    Json::Value in_value;
    in_value["code"] = R"(#include<iostream>
    int main()
    {
        std::cout << "测试程序运行";
    })";
    in_value["input"] = "";
    in_value["cpu_limit"] = 1;
    in_value["mem_limit"] = 1024 * 20;
    Json::StyledWriter writer;
    in_json = writer.write(in_value);
    std::cout << in_json << std::endl;

    CompileRun::Start(in_json,out_json);
    std::cout << out_json << std::endl;
    return 0;
}