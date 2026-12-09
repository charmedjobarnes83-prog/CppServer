## day01
写了一个客户端和服务端连接的代码<br>
server
```
创建套接字socket
初始化结构体 设置server绑定的ip和端口号
bind 绑定socket地址和文件描述符
listen 设为监听状态
accept 接收client的连接，同时能够得到client的ip和端口号
```
client
```
创建套接字socket
初始化结构体 设置client要连接的ip和端口号
connect 连接到server
```