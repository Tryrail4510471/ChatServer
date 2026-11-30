## 项目介绍
本项目是一个基于 C++ 实现的集群聊天服务器，采用网络层与业务层分离的分层架构，支持多客户端在线聊天、好友管理、群组通信及离线消息存储等核心功能。

网络层基于 muduo 网络库构建，采用 Reactor 模式处理高并发 TCP 连接；业务层按功能模块化拆分，包括 UserModel（用户）、GroupModel（群组）、FriendModel（好友关系）和 OfflineMsgModel（离线消息），各模块职责单一、便于扩展与维护。

为支持多实例部署，项目引入 Redis 作为消息队列，通过发布/订阅机制实现跨服务器的消息转发；使用 Nginx 的 stream 模块做 TCP 负载均衡，将客户端连接分发到多个 ChatServer 实例；数据持久化采用 MySQL，存储用户、好友、群组及离线消息等业务数据。此外，项目封装了数据库连接池与 Redis 客户端，以复用连接、降低开销，并保证消息在多节点间的可靠传递。

整体设计兼顾性能、可扩展性与可维护性，是一套结构清晰、贴近工程实践的 C++ 服务端项目。

## 开发环境
- cmake version 4.4.3
- g++ (Ubuntu 12.3.0-1ubuntu1~22.04.3) 12.3.0
- nginx 1.12.2
- hiredis 1.6.0
- mysql Ver 8.0.46-0ubuntu0.22.04.5 for Linux on x86_64 ((Ubuntu))

## 业务功能
用户功能：添加好友、用户私聊、在线状态控制、离线消息存储  
群组功能：创建群组、加入群组、群组成员显示  

## 数据库table设计
user（用户）、friend（好友关系）、allgroup（群组）、groupuser（群成员）、offlinemessage（离线消息）
| 表名 | 字段 |
|------|------|
| `user` | `id`、`name`、`password`、`state` |
| `friend` | `userid`、`friendid` |
| `allgroup` | `id`、`groupname`、`groupdesc` |
| `groupuser` | `groupid`、`userid`、`grouprole` |
| `offlinemessage` | `userid`、`message` |

## 待完成的工作
设计连接池：管理复用数据库的连接
历史消息存储：本地消息存储、云消息存储
