#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/epoll.h>
#include <errno.h>
#include <iostream>
#include <string>

#define max_events 1024

void setnonblocking(int fd){
    fcntl(fd, F_SETFL, fcntl(fd, F_GETFL) | O_NONBLOCK);
}

int main(){
    int sockfd = socket(AF_INET,SOCK_STREAM,0);
    struct sockaddr_in server_addr;
    bzero(&server_addr,sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(6677);
    
    bind(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr));

    listen(sockfd,SOMAXCONN);//listen怎么用

    //从此处开始为epoll内容
    int epfd = epoll_create1(0);

    struct epoll_event events[max_events],ev;
    
    bzero(&events,sizeof(events));
    bzero(&ev,sizeof(ev));
    ev.data.fd = sockfd;
    ev.events = EPOLLIN | EPOLLET;

    setnonblocking(sockfd);//将sockfd设为非阻塞模式，避免在accept时阻塞

    epoll_ctl(epfd,EPOLL_CTL_ADD,sockfd,&ev);//登记到epoll树上，监听socket的可读事件

    while(1){
        int nfds = epoll_wait(epfd,events,max_events,-1);//nfds表示返回了多少条就绪通知
        for(int i = 0;i<nfds;i++){//遍历这些就绪通知
            if(events[i].data.fd == sockfd){//sockfd是监听文件描述符，说明有新客户端连接
                struct sockaddr_in client_addr;
                bzero(&client_addr,sizeof(client_addr));
                socklen_t client_addr_len = sizeof(client_addr);

                int client_sockfd = accept(sockfd,(struct sockaddr*)&client_addr,&client_addr_len);
                std::cout << "new client fd: " << client_sockfd << " ip: " << inet_ntoa(client_addr.sin_addr) << 
                " port: " << ntohs(client_addr.sin_port) << std::endl;

                //以下这部分代码和循环外主代码部分相同，都是对新连接的客户端进行epoll注册，监听其可读事件
                bzero(&ev,sizeof(ev));
                ev.data.fd = client_sockfd;
                ev.events = EPOLLIN | EPOLLET;
                setnonblocking(client_sockfd);//将client_sockfd设为非阻塞模式，
                epoll_ctl(epfd,EPOLL_CTL_ADD,client_sockfd,&ev);//登记到epoll树上，监听client_sockfd的可读事件

            }
            else if(events[i].events & EPOLLIN){//有已经连接过的客户端发来数据

            }

        }
    }


}