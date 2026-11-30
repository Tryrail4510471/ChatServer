boost库编译安装部分
./b2 -j8
./b2 install

muduo库编译
https://blog.csdn.net/QIANGWEIYUAN/article/details/89023980

mysql8.0
// 安装mysql和开发包
sudo apt-get install libmysqlclient-dev mysql-server
//登陆修改密码
mysql -u debian-sys-maint -pVOwruA84SuPOGWCc 
ALTER USER 'root'@'localhost' IDENTIFIED BY '123456';

// 查看字符编码
show variables like "char%";

// root登陆
mysql -u root -p
// sudo用户免密登陆
sudo mysql -u root

// 修改认证插件,设置密码
ALTER USER 'root'@'localhost' IDENTIFIED WITH mysql_native_password BY '123456';
FLUSH PRIVILEGES;

// 建表语句: User, Friend, AllGroup, GroupUser, OfflineMessage
CREATE TABLE `User` (
    `id` INT PRIMARY KEY AUTO_INCREMENT COMMENT '用户id',
    `name` VARCHAR(50) NOT NULL UNIQUE COMMENT '用户名',
    `password` VARCHAR(50) NOT NULL COMMENT '用户密码',
    `state` ENUM('online', 'offline') DEFAULT 'offline' COMMENT '当前登陆状态'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

// 导入sql的表结构和数据导出文件
CREATE DATABASE IF NOT EXISTS chat_db DEFAULT CHARSET=utf8mb4;
USE chat_db;
source /home/mith/Downloads/【高级】C++项目-集群聊天服务器-软件分层设计和高性能服务开发/资料/chat.sql

=======
#更改密码登陆策略
ALTER USER 'root'@'localhost' IDENTIFIED WITH mysql_native_password BY '123456'; 
FLUSH PRIVILEGES;

#增删改查
update user set state = 'offline' where id = 22;

#联合查询friend,user
userid => friendid(很多)
select a.id,a.name,a.state from user 
a inner join 
friend b on b.friendid = a.id where b.userid = '%d'

Json消息
#注册用户
telnet 127.0.0.1 6000
安全退出telnet
ctrl+] = ^]
quit

{"msgid":3,"name":"zhang san","password":"123456"}
{"msgid":3,"name":"li si","password":"123456"}

#登陆
{"msgid":1,"id":22,"password":"123456"}
{"msgid":1,"id":23,"password":"123456"}
登陆失败
{"msgid":1,"id":15,"password":"123456"}

发送消息
{"msgid":5,"id":22,"from":"zhang san","to":23,"msg":"hello 23"}

{"msgid":5,"id":23,"from":"li si","to":22,"msg":"hello zhangsan"}

添加好友
{"msgid":6,"id":22,"friendid":23}


nginx编译
tar -xvf nginx
解决glibc旧版本的bug
vim src/os/unix/ngx_user.c
找到第 36 行，注释掉
cd.current_salt[0] = ~salt[0];
root下编译tcp负载均衡选项,无视警告错误
./configure --with-stream  --with-cc-opt="-Wno-error"
make && make install

检查文件
cd /usr/local/nginx
conf/nginx.conf 配置文件
sbin/nginx 可执行文件

负载均衡配置
# nginx tcp loadbalance config
stream { 
    upstream MyServer {
        server 127.0.0.1:6000 weight=1 max_fails=3 fail_timeout=30s;    // 心跳监测3次 超时时间30s
        server 127.0.0.1:6002 weight=1 max_fails=3 fail_timeout=30s;    // 根据服务器的性能和负载来设置权重
    }

    server {
        proxy_connect_timeout ls;
        #proxy_timeout 3s;                                              // 连接3秒后断开,但是在chatserver长连接服务器不需要
        listen 8000;
        proxy_pass MyServer;
        tcp_nodelay on;
    }
}

加载新配置启动
nginx -s reload
nginx -s stop

redis模块修改
添加redis.hpp redis.cpp
ChatService 注册回调, 添加数据操作对象_redis
登陆成功逻辑: 向redis订阅通道
退出逻辑: loginout, closeexecept 给对应id取消订阅
聊天逻辑: chat groupchat 查询是否在线时新增"向redis查询toid用户是否在线的分支判断"

模拟发送消息时redis的调用路径
先明确 每个用户登陆时都会订阅(suscribe)自己的频道, 服务器通过redis要对该用户发送信息只需要对该id的频道发布(publish)即可
user:chat:22:hello
clientmain : chat(){解析命令, 序列化拼装的json对象(id, name, toid),发送给负载均衡器->选择服务器}
servermain :  连接本身已经建立, moduo库中的eventloop接收到序列化的js对象, 解析msdid, 执行绑定好的one_chat()回调函数

one_chat(): 
情况1: toid在当前服务器的connmap中, 直接conn->send()发送
情况2: toid在connmap中找不到, 查询数据库toid的在线情况, 通过_redis.publish(toid, msg)发布到toid的频道
