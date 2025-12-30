#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

#include "kvs_config.h"
#include "kvs_persis.h"
#include "kvs_engine_rbtree.h"
#include "memory_pool.h"
#if ENABLE_RBTREE


rbtree_node *rbtree_mini(rbtree *T, rbtree_node *x) {
	while (x->left != T->nil) {
		x = x->left;
	}
	return x;
}

rbtree_node *rbtree_maxi(rbtree *T, rbtree_node *x) {
	while (x->right != T->nil) {
		x = x->right;
	}
	return x;
}

rbtree_node *rbtree_successor(rbtree *T, rbtree_node *x) {
	rbtree_node *y = x->parent;

	if (x->right != T->nil) {
		return rbtree_mini(T, x->right);
	}

	while ((y != T->nil) && (x == y->right)) {
		x = y;
		y = y->parent;
	}
	return y;
}


void rbtree_left_rotate(rbtree *T, rbtree_node *x) {

	rbtree_node *y = x->right;  // x  --> y  ,  y --> x,   right --> left,  left --> right

	x->right = y->left; //1 1
	if (y->left != T->nil) { //1 2
		y->left->parent = x;
	}

	y->parent = x->parent; //1 3
	if (x->parent == T->nil) { //1 4
		T->root = y;
	} else if (x == x->parent->left) {
		x->parent->left = y;
	} else {
		x->parent->right = y;
	}

	y->left = x; //1 5
	x->parent = y; //1 6
}


void rbtree_right_rotate(rbtree *T, rbtree_node *y) {

	rbtree_node *x = y->left;

	y->left = x->right;
	if (x->right != T->nil) {
		x->right->parent = y;
	}

	x->parent = y->parent;
	if (y->parent == T->nil) {
		T->root = x;
	} else if (y == y->parent->right) {
		y->parent->right = x;
	} else {
		y->parent->left = x;
	}

	x->right = y;
	y->parent = x;
}

void rbtree_insert_fixup(rbtree *T, rbtree_node *z) {

	while (z->parent->color == RED) { //z ---> RED
		if (z->parent == z->parent->parent->left) {
			rbtree_node *y = z->parent->parent->right;
			if (y->color == RED) {
				z->parent->color = BLACK;
				y->color = BLACK;
				z->parent->parent->color = RED;

				z = z->parent->parent; //z --> RED
			} else {

				if (z == z->parent->right) {
					z = z->parent;
					rbtree_left_rotate(T, z);
				}

				z->parent->color = BLACK;
				z->parent->parent->color = RED;
				rbtree_right_rotate(T, z->parent->parent);
			}
		}else {
			rbtree_node *y = z->parent->parent->left;
			if (y->color == RED) {
				z->parent->color = BLACK;
				y->color = BLACK;
				z->parent->parent->color = RED;

				z = z->parent->parent; //z --> RED
			} else {
				if (z == z->parent->left) {
					z = z->parent;
					rbtree_right_rotate(T, z);
				}

				z->parent->color = BLACK;
				z->parent->parent->color = RED;
				rbtree_left_rotate(T, z->parent->parent);
			}
		}
		
	}

	T->root->color = BLACK;
}


void rbtree_insert(rbtree *T, rbtree_node *z) {

	rbtree_node *y = T->nil;
	rbtree_node *x = T->root;

	while (x != T->nil) {
		y = x;
#if ENABLE_KEY_CHAR

		if (strcmp(z->key, x->key) < 0) {
			x = x->left;
		} else if (strcmp(z->key, x->key) > 0) {
			x = x->right;
		} else {
			return ;
		}

#else
		if (z->key < x->key) {
			x = x->left;
		} else if (z->key > x->key) {
			x = x->right;
		} else { //Exist
			return ;
		}
#endif
	}

	z->parent = y;
	if (y == T->nil) {
		T->root = z;
#if ENABLE_KEY_CHAR
	} else if (strcmp(z->key, y->key) < 0) {
#else
	} else if (z->key < y->key) {
#endif
		y->left = z;
	} else {
		y->right = z;
	}

	z->left = T->nil;
	z->right = T->nil;
	z->color = RED;

	rbtree_insert_fixup(T, z);
	T->pair_count ++;
}

void rbtree_delete_fixup(rbtree *T, rbtree_node *x) {

	while ((x != T->root) && (x->color == BLACK)) {
		if (x == x->parent->left) {

			rbtree_node *w= x->parent->right;
			if (w->color == RED) {
				w->color = BLACK;
				x->parent->color = RED;

				rbtree_left_rotate(T, x->parent);
				w = x->parent->right;
			}

			if ((w->left->color == BLACK) && (w->right->color == BLACK)) {
				w->color = RED;
				x = x->parent;
			} else {

				if (w->right->color == BLACK) {
					w->left->color = BLACK;
					w->color = RED;
					rbtree_right_rotate(T, w);
					w = x->parent->right;
				}

				w->color = x->parent->color;
				x->parent->color = BLACK;
				w->right->color = BLACK;
				rbtree_left_rotate(T, x->parent);

				x = T->root;
			}

		} else {

			rbtree_node *w = x->parent->left;
			if (w->color == RED) {
				w->color = BLACK;
				x->parent->color = RED;
				rbtree_right_rotate(T, x->parent);
				w = x->parent->left;
			}

			if ((w->left->color == BLACK) && (w->right->color == BLACK)) {
				w->color = RED;
				x = x->parent;
			} else {

				if (w->left->color == BLACK) {
					w->right->color = BLACK;
					w->color = RED;
					rbtree_left_rotate(T, w);
					w = x->parent->left;
				}

				w->color = x->parent->color;
				x->parent->color = BLACK;
				w->left->color = BLACK;
				rbtree_right_rotate(T, x->parent);

				x = T->root;
			}

		}
	}

	x->color = BLACK;
}

rbtree_node *rbtree_delete(rbtree *T, rbtree_node *z) {

	rbtree_node *y = T->nil;
	rbtree_node *x = T->nil;

	if ((z->left == T->nil) || (z->right == T->nil)) {
		y = z;
	} else {
		y = rbtree_successor(T, z);
	}

	if (y->left != T->nil) {
		x = y->left;
	} else if (y->right != T->nil) {
		x = y->right;
	}

	x->parent = y->parent;
	if (y->parent == T->nil) {
		T->root = x;
	} else if (y == y->parent->left) {
		y->parent->left = x;
	} else {
		y->parent->right = x;
	}

	if (y != z) {
#if ENABLE_KEY_CHAR

		void *tmp = z->key;
		z->key = y->key;
		y->key = tmp;
		unsigned int tmp_length;
		tmp_length = z->key_length;
		z->key_length = y->key_length;
		y->key_length = tmp_length;

		tmp = z->value;
		z->value= y->value;
		y->value = tmp;
		tmp_length = z->value_length;
		z->value_length = y->value_length;
		y->value_length = tmp_length;

#else
		z->key = y->key;
		z->value = y->value;
#endif
	}

	if (y->color == BLACK) {
		rbtree_delete_fixup(T, x);
	}
	T->pair_count--;
	return y;
}

rbtree_node *rbtree_search(rbtree *T, char *key, unsigned int key_length) {
    rbtree_node *node = T->root;

    while (node != T->nil) {
        // 1. 获取两个 key 的最小长度，防止比较时内存越界
        unsigned int min_len = (key_length < node->key_length) ? key_length : node->key_length;
        
        // 2. 使用 memcmp，不仅安全，而且支持二进制 Key（不依赖 \0）
        int res = memcmp(key, node->key, min_len);

        if (res < 0) {
            node = node->left;
        } else if (res > 0) {
            node = node->right;
        } else {
            // 3. 进入到这里说明前缀完全一致，此时必须比较长度
            if (key_length < node->key_length) {
                node = node->left;   // 查找键更短，往左走
            } else if (key_length > node->key_length) {
                node = node->right;  // 查找键更长，往右走
            } else {
                return node;         // 只有内容一致且长度完全相等，才是我们要找的 Key
            }
        }
    }
    return T->nil; // 没找到
}


void rbtree_traversal(rbtree *T, rbtree_node *node) {
	if (node != T->nil) {
		rbtree_traversal(T, node->left);
#if ENABLE_KEY_CHAR
		printf("key:%s, value:%s\n", node->key, (char *)node->value);
#else
		printf("key:%d, color:%d\n", node->key, node->color);
#endif
		rbtree_traversal(T, node->right);
	}
}


typedef struct _rbtree kvs_rbtree_t; 

kvs_rbtree_t global_rbtree;

// 5 + 2
int kvs_rbtree_init(kvs_rbtree_t *inst) {

	if (inst == NULL) return 1;

	inst->nil = (rbtree_node*)kvs_malloc(sizeof(rbtree_node));
	inst->nil->color = BLACK;
	inst->root = inst->nil;
	inst->pair_count = 0;
	return 0;

}

void kvs_rbtree_destory(kvs_rbtree_t *inst) {

	if (inst == NULL) return ;

	rbtree_node *node = NULL;

	while (!(node = inst->root)) {
		
		rbtree_node *mini = rbtree_mini(inst, node);
		
		rbtree_node *cur = rbtree_delete(inst, mini);
		kvs_free(cur);
		
	}

	kvs_free(inst->nil);

	return ;

}


int kvs_rbtree_set(kvs_rbtree_t *inst, char *key, unsigned int key_length, char *value, unsigned int value_length) {

	if (!inst || !key || !value) return -1;
	rbtree_node *node = rbtree_search(inst, key, key_length);
	if(node != inst->nil && node != NULL)return 1;
	node = (rbtree_node*)kvs_malloc(sizeof(rbtree_node));
		
	node->key = kvs_malloc(key_length + 1);
	if (!node->key) return -2;
 	memset(node->key, 0, key_length + 1);
	strncpy(node->key, key, key_length);
	node->key[key_length] = '\0';
	node->key_length = key_length;
	
	node->value = kvs_malloc(value_length + 1);
	if (!node->value) return -2;
	memset(node->value, 0, value_length + 1);
	strncpy(node->value, value, value_length);
	node->value[value_length] = '\0';
	node->value_length = value_length;

	rbtree_insert(inst, node);

	return 0;
}


int kvs_rbtree_get(kvs_rbtree_t *inst, char *key, unsigned int key_length, const char** value, unsigned int* value_length)  {

	// @return: <0 error; =0 find element; >0 element not exist

	if(value != NULL) *value = NULL;
	if(value_length != NULL) *value_length = 0;
	if (!inst || !key) return -1;
	rbtree_node *node = rbtree_search(inst, key, key_length);
	if (!node) return 1; // no exist
	if (node == inst->nil) return 1;

	*value = node->value;
	*value_length = node->value_length;

	return 0;
}

int kvs_rbtree_del(kvs_rbtree_t *inst, char *key, unsigned int key_length) {

	if (!inst || !key) return -1;

	rbtree_node *node = rbtree_search(inst, key, key_length);
	if (!node || node == inst->nil) return 1;
	
	rbtree_node *cur = rbtree_delete(inst, node);
	kvs_free(cur);

	return 0;
}

int kvs_rbtree_mod(kvs_rbtree_t *inst, char *key, unsigned int key_length, char *value, unsigned int value_length) {

	if (!inst || !key || !value) return -1;

	rbtree_node *node = rbtree_search(inst, key, key_length);
	if (!node) return 1; // no exist
	if (node == inst->nil) return 1;
	
	kvs_free(node->value);

	node->value = kvs_malloc(value_length + 1);
	if (!node->value) return -2;
	
	memset(node->value, 0, value_length + 1);
	strncpy(node->value, value, value_length);
	node->value[value_length] = '\0';

	return 0;

}

int kvs_rbtree_exist(kvs_rbtree_t *inst, char *key, unsigned int key_length) {

	if (!inst || !key) return -1;

	rbtree_node *node = rbtree_search(inst, key, key_length);
	if (!node) return 0; // no exist
	if (node == inst->nil) return 0;

	return 1;
}


static void init_engine(void){
	kvs_rbtree_init(&global_rbtree);
}

static void destory_engine(void){
	kvs_rbtree_destory(&global_rbtree);
}

static int set(char *key, unsigned int key_length, char *value, unsigned int value_length){
	return kvs_rbtree_set(&global_rbtree, key, key_length, value, value_length);
}

static int get(char *key, unsigned int key_length, const char** value, unsigned int* value_length){
	return kvs_rbtree_get(&global_rbtree, key, key_length, value, value_length);
}

static int mod(char *key, unsigned int key_length, char *value, unsigned int value_length){
	return kvs_rbtree_mod(&global_rbtree, key, key_length, value, value_length);
}

static int del(char *key, unsigned int key_length){
	return kvs_rbtree_del(&global_rbtree, key, key_length);
}

static int exist(char *key, unsigned int key_length){
	return kvs_rbtree_exist(&global_rbtree, key, key_length);
}

static int __rbtree_traverse_save(FILE *file, rbtree *T, rbtree_node *node){
	if(node != T->nil){
		char *key = node->key;
		char *value = node->value;
		unsigned int key_length = node->key_length;
		unsigned int value_length = node->value_length;
		kvs_persis_save_kv(file, key, key_length, value, value_length);
	}
	else return 0;
	__rbtree_traverse_save(file, T, node->left);
	__rbtree_traverse_save(file, T, node->right);
	return 0;
}

static int rbtree_traverse_save(FILE* file){
	if(file == NULL) return -1;
	return __rbtree_traverse_save(file, &global_rbtree, global_rbtree.root);
}


static int save(){
	if(global_config.data_path[0] != '\0'){
		char file_path_name[256];
		mkdir(global_config.data_path, 0755);
		sprintf(file_path_name, "%s%s", global_config.data_path, KVS_ENGINE_RBTREE_DATA_FILE_NAME);
		kvs_persis_save(file_path_name, rbtree_traverse_save);
		return 0;
	}
	else{
		kvs_persis_save(KVS_ENGINE_RBTREE_DATA_FILE_NAME, rbtree_traverse_save);
		return 0;
	}
}

static int load(){
	if(global_config.data_path[0] != '\0'){
		char file_path_name[256];
		sprintf(file_path_name, "%s%s", global_config.data_path, KVS_ENGINE_RBTREE_DATA_FILE_NAME);
		kvs_persis_load(file_path_name, set);
		return 0;
	}
	else{
		kvs_persis_load(KVS_ENGINE_RBTREE_DATA_FILE_NAME, set);
		return 0;
	}
}

/*
extern int save_kv_to_file(char *key, char *value, FILE* file);
static void save_rbtree_to_file(rbtree *T, rbtree_node *node, FILE *file) {
	if (node != T->nil) {

		char *key = node->key;
		char *value = node->value;
		if(key == NULL || value == NULL){
			printf("invalid key or value.\n");
			return;
		}
		// fputs(key, file);
		// fputs("::", file);
		// fputs(value, file);
		// fputs("\n", file);
		save_kv_to_file(key, value, file);
		// printf("key:%s, value:%s\n", key, value);
		save_rbtree_to_file(T, node->left, file);
		save_rbtree_to_file(T, node->right, file);
	}
}

static int save(char *path){
	if(path == NULL) path = "./data";
	FILE *file = fopen(path, "w");
	if(file == NULL){
		printf("save failed.\n");
		return -1;
	}
	save_rbtree_to_file(&global_rbtree, global_rbtree.root, file);
	fclose(file);
	return 0;
}

static int load_from_file(char *path){
	if(path == NULL) path = "./data";
	FILE* file = fopen(path, "r");
	if(file == NULL){
		return -1;
	}
	// char buffer[LINE_MAX];
	// while(NULL != fgets(buffer, LINE_MAX, file)){
	// 	int length = strlen(buffer);
	// 	buffer[length -1] = '\0';
	// 	char *key = strtok(buffer, "::");
	// 	char *value = strtok(NULL, "::");
	// 	if(key == NULL || value == NULL) continue;
	// 	set(key, value);
	// }


	int kv_length = 0;
	fread(&kv_length, 4, 1, file);
	while(0 == feof(file)){
		char *buffer = kvs_malloc(kv_length);
		fread(buffer, kv_length, 1, file);
		buffer[kv_length - 1] = '\0';
		char *key = strtok(buffer, " ");
		char *value = buffer + strlen(key) + 1;
		set(key,0, value,0);
		kvs_free(buffer);
		fread(&kv_length, 4, 1, file);
	}
	fclose(file);
	return 0;
}

extern int cmd_log(char *path, char *cmd, char *key, char *value);
extern int recovery(char *path);

kvs_engine_t kvs_engine_rbtree = {
	.status = 0,
	.init_engine = init_engine,
	.destory_engine = destory_engine,
	.set = set,
	.get = get,
	.mod = mod,
	.del = del,
	.exist = exist,
	.save = save,
	.load_from_file = load_from_file,
	.log = cmd_log,
	.recovery = recovery,
};
*/
kvs_engine_t kvs_engine_rbtree = {
	.status = 0,
	.init_engine = init_engine,
	.destory_engine = destory_engine,
	.set = set,
	.get = get,
	.mod = mod,
	.del = del,
	.exist = exist,
	.save = save,
	.load = load,
};

#endif