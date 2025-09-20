#pragma once

#include <iostream>
#include <string>
#include <mutex>
#include <cassert>
#include "../comm/util.hpp"
#include "../comm/log.hpp"
#include "oj_model.hpp"
#include "oj_view.hpp"

namespace ns_control
{
    using namespace ns_log;
    using namespace ns_util;
    using namespace ns_model;
    using namespace ns_view;

    //提供编译运行服务的主机
    class Machine
    {
    private:
        std::string _ip;      //编译运行服务ip
        int _port;            //编译运行服务端口
        uint64_t _load;       //编译运行服务负载
        std::mutex *_pmutex;  // mutex禁止拷贝使用指针
    public:
        Machine():_ip(""),_port(0),_load(0),_pmutex(nullptr)
        {}
        ~Machine()
        {}
    };

    //负载均衡模块
    const std::string machine_service_conf = "./conf/machine_service.conf";
    class LoadBalance
    {
    private:
        //为我们提供编译运行服务的主机
        std::vector<Machine> machines;//使用vector进行管理，可以使用下标代替相应主机id

        std::vector<int> online;//所有在线主机的id
        std::vector<int> offline;//所有离线主机的id
    public:
        LoadBalance()
        {
            assert(LoadConf(machine_service_conf));
        }
        ~LoadBalance()
        {}
        
        //加载提供编译运行服务主机的配置文件
        bool LoadConf(const std::string &machine_list)
        {

        }

        //智能选择：进行负载均衡
        bool SmartChoice()
        {

        }

        void OfflineMachine()
        {

        }

        void OnlineMachine()
        {

        }
    };

    class Control
    {
        private:
        Model _model;//提供后台数据
        View  _view; //提供html渲染功能
        public:

        //获取所有题目信息，构建字符串，本质是html文本:首页题目列表信息
        bool AllQuestions(std::string& out)
        {
            //先拿到所有题目信息
            bool ret = true;
            std::vector<Question> questions;
            if(_model.GetAllQuestions(questions))
            {
                //获取到所有题目信息,将这些数据转换为html:使用ctemplate--->通过view模块实现
                _view.AllExpandHtml(questions,out);
            }
            else
            {
                out = "获取题目失败,形成题目列表失败";
                ret = false;
            }
            return ret;
        }

        //获取单个题目信息，构建html文本：具体题目信息
        bool OneQuestion(std::string& out,std::string& number)
        {
            bool ret = true;
            Question q;
            //通过编号拿到一道题目的信息
            if(_model.GetOneQuestion(number,q))
            {
                _view.OneExpandHtml(q,out);
            }
            else
            {
                out = "指定题目" + number + "不存在";
                ret = false;
            }
            return ret;
        }

        bool HomePage(std::string& out)
        {
            bool ret = true;
            if(!_model.GetHomePage(out))
            {
                ret = false;
                out = "获取OJ首页失败";
            }
            return ret;
        }

        void Judge(const std::string &in_json,std::string &out_json)
        {
            
        }     
    };
}