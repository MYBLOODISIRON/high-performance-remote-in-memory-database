#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kvstore.h"
#include "peer.h"
#include "kvs_engine.h"
#include "memory_pool.h"

/*
 * [1] is port

 * [2] is peer flag: 0 master; 1 servant;
 * [3] is master_address
 * [4] is masteer_port
*/

int main(int argc, char *argv[]) {
	if(argc < 3){
		printf("port and engine is nessary.\n");
		exit(-1);
	}
	int port = atoi(argv[1]);

	if(argv[2] != NULL)
		peer_flag = atoi(argv[2]);
	if(peer_flag == 1){
		if(argc < 5){
			printf("peer flag is set, master address and port is nessary.\n");
			exit(-1);
		}
		master_address = argv[3];
		master_port = atoi(argv[4]);
	}
	kvs_mp_init();
	kvs_engine_init();
	kvs_engine_load_from_file();
	kvs_engine_recovery();
#if (NETWORK_SELECT == NETWORK_REACTOR)
	reactor_start(port, kvs_protocol);  //
#elif (NETWORK_SELECT == NETWORK_PROACTOR)
	ntyco_start(port, kvs_protocol);
#elif (NETWORK_SELECT == NETWORK_NTYCO)
	proactor_start(port, kvs_protocol);
#endif

	kvs_engine_destory();
	kvs_mp_destory();
}