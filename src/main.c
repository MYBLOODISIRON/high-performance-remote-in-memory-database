#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kvstore.h"
#include "peer.h"
#include "kvs_engine.h"
#include "memory_pool.h"

/*
 * [1] is port
 * [2] is engine flag: 0 array; 1 rbtree; 2 hash;
 * [3] is peer flag: 0 master; 1 servant;
 * [4] is master_address
 * [5] is masteer_port
*/

int main(int argc, char *argv[]) {
	if(argc < 3){
		printf("port and engine is nessary.\n");
		exit(-1);
	}
	int port = atoi(argv[1]);
	int engine = atoi(argv[2]);
	if(argv[3] != NULL)
		peer_flag = atoi(argv[3]);
	if(peer_flag == 1){
		if(argc < 6){
			printf("peer flag is set, master address and port is nessary.\n");
			exit(-1);
		}
		master_address = argv[4];
		master_port = atoi(argv[5]);
	}
	kvs_mp_init();
	select_kvs_engine(engine);
	kvs_engine->init_engine(NULL);
	kvs_engine->load_from_file(NULL);
	kvs_engine->recovery(NULL);
#if (NETWORK_SELECT == NETWORK_REACTOR)
	reactor_start(port, kvs_protocol);  //
#elif (NETWORK_SELECT == NETWORK_PROACTOR)
	ntyco_start(port, kvs_protocol);
#elif (NETWORK_SELECT == NETWORK_NTYCO)
	proactor_start(port, kvs_protocol);
#endif

	kvs_engine->destory_engine();
	kvs_mp_destory();
}