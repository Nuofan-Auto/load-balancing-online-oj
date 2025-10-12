#pragma once
#include <iostream>
#include <signal.h>
#include "../comm/httplib.h"
#include "oj_control.hpp"
#include "user_control.hpp"

using namespace httplib;
using namespace ns_control;
using namespace ns_user_control;

// 全局控制器
static Control ctrl;
static UserControl user_ctrl; // 用户控制器

// ... 原有的Recovery函数 ...

// 首先,这些功能路由都是在回调中进行json串的解析,不希望这样,后面进行统一的修改(待修改)

// 用户注册路由: POST /register
// 请求body: {"username":"zhangsan", "password":"123456", "email":"xxx@example.com"}
// 返回: {"status":0, "msg":"注册成功"} 或 {"status":-1, "msg":"错误信息"}
void HandleRegister(const Request &req, Response &resp)
{
    // 解析请求body
    Json::Reader reader;
    Json::Value req_json;
    if (!reader.parse(req.body, req_json))
    {
        Json::Value resp_json;
        resp_json["status"] = -1;
        resp_json["msg"] = "JSON格式错误";
        resp.set_content(resp_json.toStyledString(), "application/json;charset=utf-8");
        return;
    }

    std::string username = req_json["username"].asString();
    std::string password = req_json["password"].asString();
    std::string email = req_json["email"].asString();

    // 调用用户控制层注册
    std::string error_msg;
    Json::Value resp_json;

    if (user_ctrl.Register(username, password, email, &error_msg))
    {
        resp_json["status"] = 0;
        resp_json["msg"] = "注册成功";
    }
    else
    {
        resp_json["status"] = -1;
        resp_json["msg"] = error_msg;
    }

    resp.set_content(resp_json.toStyledString(), "application/json;charset=utf-8");
}

// 用户登录路由: POST /login
// 请求body: {"username":"zhangsan", "password":"123456"}
// 返回: {"status":0, "token":"xxx", "user":{...}} 或 {"status":-1, "msg":"错误信息"}
void HandleLogin(const Request &req, Response &resp)
{
    Json::Reader reader;
    Json::Value req_json;
    if (!reader.parse(req.body, req_json))
    {
        Json::Value resp_json;
        resp_json["status"] = -1;
        resp_json["msg"] = "JSON格式错误";
        resp.set_content(resp_json.toStyledString(), "application/json;charset=utf-8");
        return;
    }

    std::string username = req_json["username"].asString();
    std::string password = req_json["password"].asString();

    std::string token;
    User user;
    std::string error_msg;
    Json::Value resp_json;

    if (user_ctrl.Login(username, password, &token, &user, &error_msg))
    {
        resp_json["status"] = 0;
        resp_json["token"] = token;
        resp_json["user"]["user_id"] = user.user_id;
        resp_json["user"]["username"] = user.username;
        resp_json["user"]["email"] = user.email;
        resp_json["user"]["role"] = user.role;
        resp_json["user"]["total_submit"] = user.total_submit;
        resp_json["user"]["accepted_count"] = user.accepted_count;
    }
    else
    {
        resp_json["status"] = -1;
        resp_json["msg"] = error_msg;
    }

    resp.set_content(resp_json.toStyledString(), "application/json;charset=utf-8");
}

// 用户登出路由: POST /logout
// 请求header: Authorization: Bearer <token>
void HandleLogout(const Request &req, Response &resp)
{
    // 从header获取token:token属于header中的一个属性
    std::string auth_header = req.get_header_value("Authorization");
    Json::Value resp_json;

    if (auth_header.empty() || auth_header.find("Bearer ") != 0)
    {
        resp_json["status"] = -1;
        resp_json["msg"] = "缺少token";
        resp.set_content(resp_json.toStyledString(), "application/json;charset=utf-8");
        return;
    }

    std::string token = auth_header.substr(7); // 去掉"Bearer ":这是token的标准前缀

    if (user_ctrl.Logout(token))
    {
        resp_json["status"] = 0;
        resp_json["msg"] = "登出成功";
    }
    else
    {
        resp_json["status"] = -1;
        resp_json["msg"] = "登出失败";
    }

    resp.set_content(resp_json.toStyledString(), "application/json;charset=utf-8");
}

// 获取用户信息路由: GET /user/:user_id
// 请求header: Authorization: Bearer <token>
// 返回: {"status":0, "user":{...}} 或 {"status":-1, "msg":"错误信息"}
void HandleGetUserInfo(const Request &req, Response &resp)
{
    // 验证token
    std::string auth_header = req.get_header_value("Authorization");
    Json::Value resp_json;

    if (auth_header.empty() || auth_header.find("Bearer ") != 0)
    {
        resp_json["status"] = -1;
        resp_json["msg"] = "未登录";
        resp.set_content(resp_json.toStyledString(), "application/json;charset=utf-8");
        return;
    }

    std::string token = auth_header.substr(7);
    User current_user;
    if (!user_ctrl.ValidateToken(token, &current_user))
    {
        resp_json["status"] = -1;
        resp_json["msg"] = "token无效";
        resp.set_content(resp_json.toStyledString(), "application/json;charset=utf-8");
        return;
    }

    // 获取要查询的user_id
    int user_id = atoi(req.matches[1].str().c_str());
    User user;

    if (user_ctrl.GetUserProfile(user_id, &user))
    {
        resp_json["status"] = 0;
        resp_json["user"]["user_id"] = user.user_id;
        resp_json["user"]["username"] = user.username;
        resp_json["user"]["email"] = user.email;
        resp_json["user"]["total_submit"] = user.total_submit;
        resp_json["user"]["accepted_count"] = user.accepted_count;
        resp_json["user"]["create_time"] = (Json::Int64)user.create_time;
    }
    else
    {
        resp_json["status"] = -1;
        resp_json["msg"] = "用户不存在";
    }

    resp.set_content(resp_json.toStyledString(), "application/json;charset=utf-8");
}

// 获取排行榜路由: GET /ranking?limit=100
// 返回: {"status":0, "ranking":[{...}, {...}]}
void HandleGetRanking(const Request &req, Response &resp)
{
    int limit = 100;
    if (req.has_param("limit"))
    {
        limit = atoi(req.get_param_value("limit").c_str());
    }

    std::vector<User> ranking;
    Json::Value resp_json;

    if (user_ctrl.GetUserRanking(ranking, limit))
    {
        resp_json["status"] = 0;
        for (size_t i = 0; i < ranking.size(); i++)
        {
            Json::Value user_json;
            user_json["rank"] = (int)(i + 1);
            user_json["user_id"] = ranking[i].user_id;
            user_json["username"] = ranking[i].username;
            user_json["total_submit"] = ranking[i].total_submit;
            user_json["accepted_count"] = ranking[i].accepted_count;
            resp_json["ranking"].append(user_json);
        }
    }
    else
    {
        resp_json["status"] = -1;
        resp_json["msg"] = "获取排行榜失败";
    }

    resp.set_content(resp_json.toStyledString(), "application/json;charset=utf-8");
}

// 修改原有的判题路由，添加用户验证和判题后用户提交数和通过数更改
// POST /judge/:number
// 请求header: Authorization: Bearer <token>
// 请求body: {"code":"...", "input":"..."}
void HandleJudge(const Request &req, Response &resp)
{
    // 1. 验证用户token
    std::string auth_header = req.get_header_value("Authorization");
    Json::Value resp_json;

    if (auth_header.empty() || auth_header.find("Bearer ") != 0)
    {
        resp_json["status"] = -1;
        resp_json["msg"] = "未登录，请先登录";
        resp.set_content(resp_json.toStyledString(), "application/json;charset=utf-8");
        return;
    }

    std::string token = auth_header.substr(7);
    User user;
    if (!user_ctrl.ValidateToken(token, &user))
    {
        resp_json["status"] = -1;
        resp_json["msg"] = "token无效,请重新登录";
        resp.set_content(resp_json.toStyledString(), "application/json;charset=utf-8");
        return;
    }

    // 2. 获取题目编号
    std::string number = req.matches[1];

    // 3. 调用原有的判题逻辑
    std::string result_json;
    ctrl.Judge(number, req.body, &result_json);

    // 4. 解析判题结果，更新用户统计
    Json::Reader reader;
    Json::Value result;
    reader.parse(result_json, result);

    int status = result["status"].asInt(); // 假设0表示AC
    bool accepted = (status == 0);

    // 5. 记录提交并更新统计
    user_ctrl.RecordSubmission(user.user_id, number, status);
    user_ctrl.UpdateUserStats(user.user_id, accepted);

    // 6. 返回判题结果
    resp.set_content(result_json, "application/json;charset=utf-8");
}

int main()
{
    // 注册信号处理
    signal(SIGPIPE, SIG_IGN);

    // 创建HTTP服务器
    Server svr;

    // 设置静态资源目录（原有的）
    // svr.set_base_dir("./wwwroot");这个是用于自动完成静态文件处理的

    // ========== 用户管理相关路由 ==========
    svr.Post("/register", HandleRegister);        // 用户注册
    svr.Post("/login", HandleLogin);              // 用户登录
    svr.Post("/logout", HandleLogout);            // 用户登出
    svr.Get(R"(/user/(\d+))", HandleGetUserInfo); // 获取用户信息
    svr.Get("/ranking", HandleGetRanking);        // 获取排行榜

    // 修改后的判题路由 - 需要登录
    svr.Post(R"(/judge/(\d+))", HandleJudge);

    // ========== 启动服务器 ==========
    svr.listen("0.0.0.0", 8080);

    return 0;
}