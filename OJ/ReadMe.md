# 1. 项目介绍
    一款C++的在线OJ刷题平台

# 2. 项目结构
    1. comm:公共方法类模块
    2. compile_server:后端编译运行模块
    3. oj_server:提供OJ平台，与前端交互模块

# 3. 如何编译运行

## 3.1 编译
    cd OJ
    make
    make output

## 3.2 运行
    运行oj_server模块
    cd output/oj_server
    ./oj_server port(具体端口号)

    运行compile_server模块
    cd output/compile_server
    ./compile_server 8081
    ./compile_server 8082
    ./compile_server 8083
    启动运行的compile_server服务数以及具体绑定的端口号,可根据实际情况进行修改,但注意同时修改OJ/oj_server/conf/machine_service.conf这个配置文件

# 4. 维护
    可能实际运行过程中,存在compile_server服务挂掉的情况,oj_server提供了上线方案
    当oj_server输出日志中说明存在后台compile_server服务离线时,在命令行中输入ctrl+c,同时重新启动运行相应compile_server模块,即可完成重新上线

# 5. 模式选择
    关于oj_server题库的加载提供两种方案:文件加载方案和mysql数据库加载方案
    两种方案的oj_model的hpp文件均已提供,文件方案直接编译运行即可,数据库方案需自行部署mysqld服务端,录入题目,同时更改OJ/oj_server/oj_model_mysql.hpp文件中相关客户端连接信息
# 6. 相关测试报告
    代码质量检测和性能检测报告均在OJ目录下,可自行查看,作为参考
# 7. 项目博客
https://blog.csdn.net/2402_86037826/article/details/151991571?spm=1001.2014.3001.5502
