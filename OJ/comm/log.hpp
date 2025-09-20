#pragma once

#include <iostream>
#include <string>
#include "util.hpp"

//简单的日志模块实现
namespace ns_log
{
    using namespace ns_util;
    //日志等级
    enum
    {
        INFO,
        DEBUG,
        WARNING,
        ERROR,
        FATAL
    };

    //LOG(level) << ;
    std::ostream& Log(const std::string &level,const std::string &file_name,int line)
    {
        std::string log_message = "[";
        log_message += level;
        log_message += "] ";
        
        log_message += "[";
        log_message += file_name;
        log_message += "] ";

        log_message += "[";
        log_message += std::to_string(line);
        log_message += "] ";
        
        log_message += "[";
        log_message += TimeUtil::GetTimeStamp();
        log_message += "] ";
        std::cout << log_message;//封装的标准输出有缓冲区,不要加入换行符进行刷新
        return std::cout;//期望继续输入
    }
    #define LOG(level) Log(#level,__FILE__,__LINE__)
};