
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/time.h>


#define MAX_MSG_LENGTH		1024
#define TIME_SUB_MS(tv1, tv2)  ((tv1.tv_sec - tv2.tv_sec) * 1000 + (tv1.tv_usec - tv2.tv_usec) / 1000)


int test(int serverfd, char *request_msg, char *correct_response, char *test_name);
int send_msg(int connfd, char *msg, int length) {

	int res = send(connfd, msg, length, 0);
	if (res < 0) {
		perror("send");
		exit(1);
	}
	return res;
}

int recv_msg(int connfd, char *msg, int length) {

	int res = recv(connfd, msg, length, 0);
	if (res < 0) {
		perror("recv");
		exit(1);
	}
	return res;

}




void testcase(int connfd, char *msg, char *pattern, char *casename) {

	if (!msg || !pattern || !casename) return ;

	send_msg(connfd, msg, strlen(msg));

	char result[MAX_MSG_LENGTH] = {0};
	recv_msg(connfd, result, MAX_MSG_LENGTH);

	if (strcmp(result, pattern) == 0) {
		printf("==> PASS ->  %s\n", casename);
	} else {
		printf("==> FAILED -> %s, '%s' != '%s' \n", casename, result, pattern);
		exit(1);
	}

}



int connect_tcpserver(const char *ip, unsigned short port) {

	int connfd = socket(AF_INET, SOCK_STREAM, 0);

	struct sockaddr_in server_addr;
	memset(&server_addr, 0, sizeof(struct sockaddr_in));

	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = inet_addr(ip);
	server_addr.sin_port = htons(port);

	if (0 !=  connect(connfd, (struct sockaddr*)&server_addr, sizeof(struct sockaddr_in))) {
		perror("connect");
		return -1;
	}
	
	return connfd;
	
}


void array_testcase(int connfd) {

	testcase(connfd, "SET Teacher King", "OK\r\n", "SET-Teacher");
	testcase(connfd, "GET Teacher", "King\r\n", "GET-Teacher");
	testcase(connfd, "MOD Teacher Darren", "OK\r\n", "MOD-Teacher");
	testcase(connfd, "GET Teacher", "Darren\r\n", "GET-Teacher");
	testcase(connfd, "EXIST Teacher", "EXIST\r\n", "GET-Teacher");
	testcase(connfd, "DEL Teacher", "OK\r\n", "DEL-Teacher");
	testcase(connfd, "GET Teacher", "NO EXIST\r\n", "GET-Teacher");
	testcase(connfd, "MOD Teacher KING", "NO EXIST\r\n", "MOD-Teacher");
	testcase(connfd, "EXIST Teacher", "NO EXIST\r\n", "GET-Teacher");

}

void testcase_1w(int connfd) {

	int count = 100;
	int i = 0;

	struct timeval tv_begin;
	gettimeofday(&tv_begin, NULL);

	for (i = 0;i < count;i ++) {

		test(connfd, "SET Teacher King", "OK\r\n", "SET-Teacher");
		test(connfd, "GET Teacher", "King\r\n", "GET-Teacher");
		test(connfd, "MOD Teacher Darren", "OK\r\n", "MOD-Teacher");
		test(connfd, "GET Teacher", "Darren\r\n", "GET-Teacher");
		test(connfd, "EXIST Teacher", "EXIST\r\n", "GET-Teacher");
		test(connfd, "DEL Teacher", "OK\r\n", "DEL-Teacher");
		test(connfd, "GET Teacher", "NOT EXIST\r\n", "GET-Teacher");
		test(connfd, "MOD Teacher KING", "NOT EXIST\r\n", "MOD-Teacher");
		test(connfd, "EXIST Teacher", "NOT EXIST\r\n", "GET-Teacher");

	}

	struct timeval tv_end;
	gettimeofday(&tv_end, NULL);

	int time_used = TIME_SUB_MS(tv_end, tv_begin); // ms

	printf("array testcase --> time_used: %d, qps: %d\n", time_used, 90000 * 1000 / time_used);

}


void rbtree_testcase(int connfd) {

	testcase(connfd, "RSET Teacher King", "OK\r\n", "RSET-Teacher");
	testcase(connfd, "RGET Teacher", "King\r\n", "RGET-King-Teacher");
	testcase(connfd, "RMOD Teacher Darren", "OK\r\n", "RMOD-D-Teacher");
	testcase(connfd, "RGET Teacher", "Darren\r\n", "RGET-Darren-Teacher");
	testcase(connfd, "REXIST Teacher", "EXIST\r\n", "REXIST-Teacher");
	testcase(connfd, "RDEL Teacher", "OK\r\n", "RDEL-Teacher");
	testcase(connfd, "RGET Teacher", "NO EXIST\r\n", "RGET-K-Teacher");
	testcase(connfd, "RMOD Teacher KING", "NO EXIST\r\n", "RMOD-K-Teacher");
	testcase(connfd, "REXIST Teacher", "NO EXIST\r\n", "REXIST-Teacher");

}

void rbtree_testcase_1w(int connfd) {

	int count = 10000;
	int i = 0;

	struct timeval tv_begin;
	gettimeofday(&tv_begin, NULL);

	for (i = 0;i < count;i ++) {

		testcase(connfd, "RSET Teacher King", "OK\r\n", "RSET-Teacher");
		testcase(connfd, "RGET Teacher", "King\r\n", "RGET-King-Teacher");
		testcase(connfd, "RMOD Teacher Darren", "OK\r\n", "RMOD-D-Teacher");
		testcase(connfd, "RGET Teacher", "Darren\r\n", "RGET-Darren-Teacher");
		testcase(connfd, "REXIST Teacher", "EXIST\r\n", "REXIST-Teacher");
		testcase(connfd, "RDEL Teacher", "OK\r\n", "RDEL-Teacher");
		testcase(connfd, "RGET Teacher", "NO EXIST\r\n", "RGET-K-Teacher");
		testcase(connfd, "RMOD Teacher KING", "NO EXIST\r\n", "RMOD-K-Teacher");
		testcase(connfd, "REXIST Teacher", "NO EXIST\r\n", "REXIST-Teacher");

	}

	struct timeval tv_end;
	gettimeofday(&tv_end, NULL);

	int time_used = TIME_SUB_MS(tv_end, tv_begin); // ms

	printf("rbtree testcase --> time_used: %d, qps: %d\n", time_used, 90000 * 1000 / time_used);
	
}


void rbtree_testcase_3w(int connfd) {

	int count = 10000;
	int i = 0;

	struct timeval tv_begin;
	gettimeofday(&tv_begin, NULL);

	for (i = 0;i < count;i ++) {

		char cmd[128] = {0};
		snprintf(cmd, 128, "RSET Teacher%d King%d", i, i);
		testcase(connfd, cmd, "OK\r\n", "RSET-Teacher");
	}

	for (i = 0;i < count;i ++) {

		char cmd[128] = {0};
		snprintf(cmd, 128, "RGET Teacher%d", i);

		char result[128] = {0};
		snprintf(result, 128, "King%d\r\n", i);
		
		testcase(connfd, cmd, result, "RGET-King-Teacher");
	}

	for (i = 0;i < count;i ++) {

		char cmd[128] = {0};
		snprintf(cmd, 128, "RMOD Teacher%d King%d", i, i);
		testcase(connfd, cmd, "OK\r\n", "RGET-King-Teacher");
	}

	struct timeval tv_end;
	gettimeofday(&tv_end, NULL);

	int time_used = TIME_SUB_MS(tv_end, tv_begin); // ms

	printf("rbtree testcase --> time_used: %d, qps: %d\n", time_used, 30000 * 1000 / time_used);

}

void hash_testcase(int connfd) {

	testcase(connfd, "HSET Teacher King", "OK\r\n", "HSET-Teacher");
	testcase(connfd, "HGET Teacher", "King\r\n", "HGET-King-Teacher");
	testcase(connfd, "HMOD Teacher Darren", "OK\r\n", "HMOD-D-Teacher");
	testcase(connfd, "HGET Teacher", "Darren\r\n", "HGET-Darren-Teacher");
	testcase(connfd, "HEXIST Teacher", "EXIST\r\n", "HEXIST-Teacher");
	testcase(connfd, "HDEL Teacher", "OK\r\n", "HDEL-Teacher");
	testcase(connfd, "HGET Teacher", "NO EXIST\r\n", "HGET-K-Teacher");
	testcase(connfd, "HMOD Teacher KING", "NO EXIST\r\n", "HMOD-K-Teacher");
	testcase(connfd, "HEXIST Teacher", "NO EXIST\r\n", "HEXIST-Teacher");

}


int test(int serverfd, char *request_msg, char *correct_response, char *test_name){
	if(serverfd < 0){
		printf("in function test: invalid serverfd.\n");
		return -1;
	}

	if(request_msg == NULL || correct_response == NULL){
		printf("in function test: invalid request_msg of correct_response.\n");
		return -1;
	}

	int request_msg_length = strlen(request_msg) + 1;
	send(serverfd, &request_msg_length, 4, 0);
	send(serverfd, request_msg, request_msg_length, 0);
	int response_msg_length = 0;
	recv(serverfd, &response_msg_length, 4, 0);
	char *response_buffer = (char *)malloc(response_msg_length);
	recv(serverfd, response_buffer, response_msg_length, 0);
	if(strcmp(correct_response, response_buffer) == 0){
		// printf("==>test passed -> %s\n", test_name);
	}
	else{
		printf("==>test failed -> %s, '%s' != '%s'\n", test_name, response_buffer, correct_response);
	}
	free(response_buffer);
	return 0;
}

int test_mult_statement(int serverfd){
	if(serverfd < 0) return -1;
	test(serverfd, "SET ME WANGAIWU@@GET ME@@MOD ME killy@@GET ME@@DEL ME@@GET ME", "OK\r\nWANGAIWU\r\nOK\r\nkilly\r\nOK\r\nNOT EXIST\r\n", "muilt statement");
	return 0;
}

int test_blog_insert(int serverfd){
	if(serverfd < 0) return -1;
	FILE *blog = fopen("./blog", "r");

	char title[2048];
	fgets(title, 2048, blog);
	int title_length = ftell(blog);
	fseek(blog, 0, SEEK_END);
	int total_length = ftell(blog);
	int body_length = total_length - title_length;
	fseek(blog, title_length, SEEK_SET);
	char *buffer = (char *)malloc(body_length + 3);
	fread(buffer, 1, body_length, blog);

	int key_length = title_length -1;
	title[key_length] = '\0';

	int msg_length = 6 + key_length + body_length;
	char *msg = (char*)malloc(msg_length);
	sprintf(msg, "SET %s %s", title, buffer);

	test(serverfd, msg, "OK\r\n", "send blog");

	char *get_msg = (char*)malloc(5 + body_length);
	sprintf(get_msg, "GET %s", title);
	buffer[body_length] = '\r';
	buffer[body_length + 1] = '\n';
	buffer[body_length +2] = '\0';
	test(serverfd, get_msg, buffer, "get blog");

	free(get_msg);
	free(msg);
	free(buffer);
	fclose(blog);
	return 0;
}

int is_data_in_file(char *data, FILE *file){
	if(data == NULL || file == NULL){
		printf("is_data_in_file: invalid file or data.\n");
		return -1;
	}
	int find_flag = 0;
	int data_length = strlen(data);
	int predict_read_length = data_length + 1;
	int read_length = 0;
	fread(&read_length, 4, 1, file);
	while(0 == feof(file)){
		if(read_length == predict_read_length){
			char *buffer = malloc(read_length);
			fread(buffer, read_length, 1, file);
			buffer[read_length - 1] = '\0';
			if(0 == strcmp(data, buffer)){
				find_flag = 1;
				// printf("%s\n", buffer);
			}
			free(buffer);
		}	
		else{
			fseek(file, read_length, SEEK_CUR);
		}
		fread(&read_length, 4, 1, file);
	} 
	fseek(file, 0, SEEK_SET);
	return find_flag;
}


int test_save(int serverfd){
	if(serverfd < 0) return -1;
	test(serverfd, "SET NAME WANGAIWU", "OK\r\n", "send");
	test(serverfd, "SET GENDER MAN", "OK\r\n", "send");
	test(serverfd, "SET HEIGHT 170", "OK\r\n", "send");
	test(serverfd, "SET WEIGHT 50KG", "OK\r\n", "send");
	test(serverfd, "SAVE", "OK\r\n", "save");
	FILE *data = fopen("./data", "rb");
	if(data == NULL){
		printf("fopen failed.\n");
		return -1;
	}
	int flag = 1;

	flag &= is_data_in_file("NAME WANGAIWU", data);
	flag &= is_data_in_file("GENDER MAN", data);
	flag &= is_data_in_file("HEIGHT 170", data);
	flag &= is_data_in_file("WEIGHT 50KG", data);
	if(flag){
		printf("test save passed.\n");
	}
	else{
		printf("test save failed.\n");
	}

	fclose(data);
	return flag;
}
int test_save_shutdown(int fd){
	test(fd, "GET NAME", "WANGAIWU\r\n", "test save shutdown");
	test(fd, "GET GENDER", "MAN\r\n", "test save shutdown");
	test(fd, "GET HEIGHT", "170\r\n", "test save shutdown");
	test(fd, "GET WEIGHT", "50KG\r\n", "test save shutdown");
	return 0;
}


int test_log(int serverfd){
	if(serverfd < 0) return -1;
	test(serverfd, "MOD NAME WANGAI", "OK\r\n", "send");
	test(serverfd, "MOD GENDER WOMAN", "OK\r\n", "send");
	test(serverfd, "MOD HEIGHT 190", "OK\r\n", "send");
	test(serverfd, "MOD WEIGHT 500KG", "OK\r\n", "send");
	FILE *data = fopen("./log", "rb");
	if(data == NULL){
		printf("fopen failed.\n");
		return -1;
	}
	int flag = 1;

	flag &= is_data_in_file("MOD NAME WANGAI", data);
	flag &= is_data_in_file("MOD GENDER MWOAN", data);
	flag &= is_data_in_file("MOD HEIGHT 190", data);
	flag &= is_data_in_file("MOD WEIGHT 500KG", data);
	if(flag){
		printf("test log passed.\n");
	}
	else{
		printf("test log failed.\n");
	}

	fclose(data);
	return flag;
}
int test_log_shutdown(int fd){
	test(fd, "GET NAME", "WANGAI\r\n", "test save shutdown");
	test(fd, "GET GENDER", "WOMAN\r\n", "test save shutdown");
	test(fd, "GET HEIGHT", "190\r\n", "test save shutdown");
	test(fd, "GET WEIGHT", "500KG\r\n", "test save shutdown");
	return 0;
}


int test_peer(int master_fd, int servant_fd){
	if(master_fd < 0 || servant_fd < 0){
		printf("invalid fd.\n");
		return -1;
	}
	test(master_fd, "SET CPU AMD", "OK\r\n", "send to master");
	test(servant_fd, "SET PHONE VIVO", "OK\r\n", "send to servant");

	test(servant_fd, "GET CPU", "AMD\r\n", "get from servant");
	test(master_fd, "GET PHONE", "VIVO\r\n", "get from master");
	return 0;
}

int main(int argc, char *argv[]) {

	if (argc != 4) {
		printf("arg error\n");
		return -1;
	}

	char *ip = argv[1];
	int port = atoi(argv[2]);
	int mode = atoi(argv[3]);

	int connfd = connect_tcpserver(ip, port);

	// if (mode == 0) {
	// 	rbtree_testcase_1w(connfd);
	// } else if (mode == 1) {
	// 	rbtree_testcase_3w(connfd);
	// } else if (mode == 2) {
	// 	array_testcase_1w(connfd);
	// } else if (mode == 3) {
	// 	hash_testcase(connfd);
	// }
	if(mode == 0)
		test_mult_statement(connfd);
	else if(mode == 1)
		test_blog_insert(connfd);
	else if(mode == 2)
		test_save(connfd);
	else if(mode == 3)
		test_save_shutdown(connfd);
	else if(mode == 4)
		test_log(connfd);
	else if(mode == 5)
		test_log_shutdown(connfd);
	else if(mode == 6){
		int servantfd = connect_tcpserver(ip, port +1);
		test_peer(connfd, servantfd);
	}
	else if(mode == 7)
		testcase_1w(connfd);
	

	return 0;
}



