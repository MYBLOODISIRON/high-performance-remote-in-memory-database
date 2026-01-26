all:test-fundmental test-insert-blog test-get-blog test-multi-statement test-log-before-shutdown test-log-after-shutdown test-save-before-shutdown test-save-after-shutdown  test-perf test-fundmental-resp test-perf-resp test-insert-blog-resp test-get-blog-resp test-pipleline-resp test-log-before-shutdown-resp test-log-after-shutdown-resp test-save-before-shutdown-resp test-save-after-shutdown-resp clear



KVSTORE_SRC = ../src/kvs_msg.c ../src/memory_pool.c
INCLUDE_FLAG = -I ../include -ljemalloc -lhiredis


test-fundmental:test_fundmental.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)
test-insert-blog:test_insert_blog.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)
 
test-get-blog:test_get_blog.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)
test-multi-statement:test_multi_statement.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)
test-log-before-shutdown:test_log_before_shutdown.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)
test-log-after-shutdown:test_log_after_shutdown.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)
test-save-before-shutdown:test_save_before_shutdown.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)
test-save-after-shutdown:test_save_after_shutdown.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)
test-perf:test_perf.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)


test-fundmental-resp:test_fundmental_resp.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)

test-perf-resp: test_perf_resp.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)
test-insert-blog-resp: test_insert_blog_resp.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG) 
test-get-blog-resp: test_get_blog_resp.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)
test-pipleline-resp: test_pipleline_resp.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)
test-log-before-shutdown-resp: test_log_before_shutdown_resp.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)
test-log-after-shutdown-resp: test_log_after_shutdown_resp.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)
test-save-before-shutdown-resp: test_save_before_shutdown_resp.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG) 
test-save-after-shutdown-resp: test_save_after_shutdown_resp.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)
clear: clear.c testlib.c $(KVSTORE_SRC)
	gcc -o $@ $^ $(INCLUDE_FLAG)
clean:
	rm -r test-fundmental test-insert-blog test-get-blog test-multi-statement test-log-before-shutdown test-log-after-shutdown test-save-before-shutdown test-save-after-shutdown  test-perf test-fundmental-resp test-perf-resp test-insert-blog-resp test-get-blog-resp test-pipleline-resp test-log-before-shutdown-resp test-log-after-shutdown-resp test-save-before-shutdown-resp test-save-after-shutdown-resp clear