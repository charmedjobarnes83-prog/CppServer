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
实现功能
```
体现出server和client的连接过程
无read/write，无法传递数据
```
补充
```
server中有两个fd(文件描述符)
    sockfd 用于监听新连接
    clnt_sockfd 用于与连接的client通信

client中有有一个fd
    sockfd 用于与连接的server通信
```
```
server                                 client

socket() → sockfd                      socket() → sockfd
    │                                      │
bind()                                 connect()
    │                                      │
listen()                                   │
    │                                      │
accept() → clnt_sockfd ←── TCP 连接 ────────┘
```

## day02
在day01的基础上，新增了客户端向服务端传数据的功能<br>
双向传输数据功能待添加:
```
双方均可收发的D:\zzx-project\c++\linux\socket\TCP_server  TCP_client
server和client都各自有三个线程  主线程 收线程 发线程

连接正常无数据时，read()/recv()会阻塞等待
在此代码中，read()和recv()等价
```
```
client 
    sockfd:调用connect()连接服务端，之后用它和服务端通信(read/write)

server
    sockfd:调用bind()、listen()再交给accept()接收连接
    clnt_sockfd:accept()返回新描述符，用于和客户端通信(read/write)
```
```
client                              server
sockfd  ←────── 收发数据 ──────→  clnt_sockfd
                                  sockfd
                              继续负责监听连接
```