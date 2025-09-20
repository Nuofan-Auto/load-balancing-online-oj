#include <iostream>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>
#include <signal.h>
#include <jsoncpp/json/json.h>
#include <sys/time.h>
// int main()
// {
//     // struct rlimit r;
//     // r.rlim_cur = 1;
//     // r.rlim_max = RLIM_INFINITY;
//     // setrlimit(RLIMIT_CPU,&r);
//     // while(1);

//     struct rlimit r;
//     r.rlim_cur = 1024 * 1024 * 20;//20MB
//     r.rlim_max = RLIM_INFINITY;
//     setrlimit(RLIMIT_AS,&r);
//     int count = 0;
//     while(true)
//     {
//         int *p = new int[1024 * 1024];
//         count++;
//         std::cout << count << std::endl;
//         sleep(1);
//     }
//     return 0;
// }

// int main()
// {
//     //使用json将结构化数据转换成字符串
//     // Json::Value root;
//     // root["code"] = "mycode";
//     // root["user"] = "whb";
//     // root["age"] = "16";

//     // Json::StyledWriter writer;
//     // std::string str = writer.write(root);
//     // std::cout << str << std::endl;
//     return 0;
// }

// int main()
// {
//     struct timeval t;
//     gettimeofday(&t,nullptr);
//     std::cout << t.tv_sec << std::endl;
//     return 0;
// }

// int main()
// {
//     int x(5);
// }

int main()
{
    // Json::Value root;
    // std::string json_str;
    // Json::StyledWriter writer;
    // root["name"] = "haha";
    // json_str = writer.write(root);
    // std::cout << json_str << std::endl;
    std::cout << "haha";
    return 0;
}