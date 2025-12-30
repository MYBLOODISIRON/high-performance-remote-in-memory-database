#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/epoll.h>
#include <sys/socket.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <error.h>
#include <errno.h>

#include "kvs_netframe_reactor.h"
#include "kvs_connection.h"
#include "kvs_protocol.h"
#include "kvs_config.h"

int epoll_fd;
reactor_action_t reactor_action[KVS_MAX_CONNECTION];


int kvs_netframe_listen_port(unsigned short port){
	int listening_fd = socket(AF_INET, SOCK_STREAM, 0);

	struct sockaddr_in client_addr;
	client_addr.sin_family = AF_INET;
	client_addr.sin_addr.s_addr = htonl(INADDR_ANY);
	client_addr.sin_port = htons(port);

	if(0 != bind(listening_fd, (struct sockaddr*)&client_addr, sizeof(struct sockaddr_in))){
		printf("bind failed: %s\n", strerror(errno));
		exit(-1);
	}

	listen(listening_fd, 10);
	return listening_fd;
}






int kvs_netframe_reactor_evereg(int connfd, int event_type){
	struct epoll_event event;
	event.data.fd = connfd;

	event.events = event_type;

	epoll_ctl(epoll_fd, EPOLL_CTL_ADD, connfd, &event);
	return 0;
}

int kvs_netframe_reactor_evemod(int connfd, int event_type){
	struct epoll_event event;
	event.data.fd = connfd;

	event.events = event_type;

	epoll_ctl(epoll_fd, EPOLL_CTL_MOD, connfd, &event);
	return 0;	
}

int kvs_netframe_reactor_eveunreg(int connfd){
	epoll_ctl(epoll_fd, EPOLL_CTL_DEL, connfd, NULL);
	return 0;
}






reactor_action_t* kvs_netframe_reactor_get_act(int connfd){
	if(connfd > KVS_MAX_CONNECTION){
		return NULL;
	}
	return reactor_action + connfd;
}

int kvs_netframe_reactor_reset_act(int connfd){
	if(connfd > KVS_MAX_CONNECTION){
		return -1;
	}

	reactor_action[connfd].in_action = NULL;
	reactor_action[connfd].out_action = NULL;
	return 0;
}

int kvs_netframe_reactor_actreg(int connfd, action_procedure in_action, action_procedure out_action){
	reactor_action[connfd].in_action = in_action;
	reactor_action[connfd].out_action = out_action;
	return 0;
}





int kvs_reactor_action_recv(int connfd){

	unsigned int msg_len = 0;

	if(recv(connfd, &msg_len, 4, 0) > 0){
		msg_len = ntohl(msg_len);
		kvs_connection_t *conn = kvs_get_connection(connfd);
		kvs_connection_set_rbuffer(conn, msg_len + 1);
		
		int recvd_len = 0;
		while(recvd_len < msg_len){
			recvd_len += recv(connfd, conn->recv_buffer, msg_len, 0);
		}
		
		conn->recv_buffer[msg_len] = '\0';
		conn->recv_msg_length = msg_len;
		kvs_protocol_process_request(conn);
		
		kvs_netframe_reactor_evemod(connfd, KVS_NETFRAME_REACTOR_EVENT_TYPEOUT);
		return 0;
	}
	else{
		close(connfd);
		kvs_connection_erase(connfd);
		kvs_netframe_reactor_reset_act(connfd);
		kvs_netframe_reactor_eveunreg(connfd);
		if(msg_len == 0) return 1;
		else return -1;
	}

}

int kvs_reactor_action_send(int connfd){
	kvs_connection_t *conn = kvs_get_connection(connfd);
	if(conn->send_msg_length > 0 ){
		send(connfd, conn->send_buffer, conn->send_msg_length, 0);
		conn->send_msg_length = 0;	
	}
	kvs_netframe_reactor_evemod(connfd, KVS_NETFRAME_REACTOR_EVENT_TYPEIN);
	return 0;
}

int kvs_reactor_action_accept(int listening_fd){

	struct sockaddr_in client_addr;
	socklen_t socklen = sizeof(client_addr);
	int client_fd = accept(listening_fd, (struct sockaddr*)&client_addr, &socklen);

	if(client_fd < 0){
		return -1;
	}

	kvs_netframe_reactor_evereg(client_fd, KVS_NETFRAME_REACTOR_EVENT_TYPEIN);
	kvs_netframe_reactor_actreg(client_fd, kvs_reactor_action_recv, kvs_reactor_action_send);
	return 0;
}






int kvs_netframe_reactor_init(unsigned short port){
	epoll_fd = epoll_create(1);

	int listening_fd = kvs_netframe_listen_port(port);
	kvs_netframe_reactor_evereg(listening_fd, KVS_NETFRAME_REACTOR_EVENT_TYPEIN);
	kvs_netframe_reactor_actreg(listening_fd, kvs_reactor_action_accept, NULL);
	return 0;
}


int kvs_netframe_reactor_start(unsigned short port){
	kvs_netframe_reactor_init(port);

	struct epoll_event events[1024] = {0};
	int nready = 0;
	int index = 0;
	int connfd = 0;
	reactor_action_t * action;
	while(1){
		kvs_config_reload_config();
		nready = epoll_wait(epoll_fd, events, 1024, -1);
		for(index = 0; index < nready; index ++){
			connfd = events[index].data.fd;
			action = kvs_netframe_reactor_get_act(connfd);
			if(events[index].events & EPOLLIN){
				action->in_action(connfd);
			}
			if(events[index].events & EPOLLOUT){
				action->out_action(connfd);
			}
		}
	}
	
}