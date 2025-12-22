#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "kvs_msg.h"

unsigned int kvs_msg_stat_assignment(kvs_statement_t* statement, char *stat_start){
    // return the statement length when success; otherwise return 0;
    // stattement和stat_start必须有相同的作用域
    if(statement == NULL || stat_start == NULL) return 0;
    char *position = stat_start;
    unsigned int stat_length = 0;

    statement->n_fileds = *((unsigned char*)position);
    position += 1;

    statement->cmd_length = *((unsigned int*)position);
    position += 4;

    statement->cmd = position;
    position += statement->cmd_length;

    stat_length += (5 + statement->cmd_length);

    if(statement->n_fileds > 1){
        statement->key_length = *((unsigned int*)position);
        position += 4;

        statement->key = position;
        position += statement->key_length;

        stat_length += (4 + statement->key_length);
    }
    else{
        statement->key_length = 0;
        statement->key = NULL;
    }

    if(statement->n_fileds > 2){
        statement->value_length = *((unsigned int*)position);
        position += 4;

        statement->value = position;

        stat_length += (4 + statement->value_length);
    }
    else{
        statement->value_length = 0;
        statement->value = NULL;
    }

    return stat_length;
}

unsigned int kvs_msg_stat_assignment1(kvs_statement_t* statement, char *stat_start){
    // return the statement length when success; otherwise return 0;
    // 必须使用kvs_msg_stat_reset1销毁statement
    if(statement == NULL || stat_start == NULL) return 0;
    char *position = stat_start;
    unsigned int stat_length = 0;

    statement->n_fileds = *((unsigned char*)position);
    position += 1;

    statement->cmd_length = *((unsigned int*)position);
    position += 4;

    statement->cmd = position;
    position += statement->cmd_length;

    stat_length += (5 + statement->cmd_length);

    if(statement->n_fileds > 1){
        statement->key_length = *((unsigned int*)position);
        position += 4;

        statement->key = position;
        position += statement->key_length;

        stat_length += (4 + statement->key_length);
    }
    else{
        statement->key_length = 0;
        statement->key = NULL;
    }

    if(statement->n_fileds > 2){
        statement->value_length = *((unsigned int*)position);
        position += 4;

        statement->value = position;

        stat_length += (4 + statement->value_length);
    }
    else{
        statement->value_length = 0;
        statement->value = NULL;
    }

    return stat_length;
}