#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kvs_engine.h"
#include "memory_pool.h"
#include "kvs_network_frame.h"
#include "kvs_config.h"
#include "kvs_log.h"
#include "kvs_persis.h"

int main(int argc, char *argv[]) {
	kvs_config_load_config(argv[1]);


	kvs_mp_init();
	kvs_engine_init();
	kvs_persis_load();
	kvs_log_recovery();

#if (NETWORK_SELECT == NETWORK_REACTOR)
	kvs_netframe_reactor_start(global_config.host_port);
#elif (NETWORK_SELECT == NETWORK_PROACTOR)
	ntyco_start(port, kvs_protocol);
#elif (NETWORK_SELECT == NETWORK_NTYCO)
	proactor_start(port, kvs_protocol);
#endif

	kvs_engine_destory();
	kvs_mp_destory();
}