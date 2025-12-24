#ifndef __KVS_NETFRAME_REACTOR_H__
#define __KVS_NETFRAME_REACTOR_H__

#define KVS_NETFRAME_REACTOR_EVENT_TYPEIN   EPOLLIN
#define KVS_NETFRAME_REACTOR_EVENT_TYPEOUT  EPOLLOUT


typedef int     (*action_procedure)     (int);
typedef struct kvs_netframe_reactor_action_s{
    action_procedure in_action;
    action_procedure out_action;
}reactor_action_t;

extern int kvs_netframe_reactor_start(unsigned short port);

#endif