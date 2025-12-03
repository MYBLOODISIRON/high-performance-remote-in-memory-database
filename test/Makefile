all:test-fundmental test-insert-blog test-get-blog test-multi-statement test-log-before-shutdown test-log-after-shutdown test-save-before-shutdown test-save-after-shutdown test-peer test-perf






test-fundmental:test_fundmental.c testlib.c
	gcc -o $@ $^
test-insert-blog:test_insert_blog.c testlib.c
	gcc -o $@ $^

test-get-blog:test_get_blog.c testlib.c
	gcc -o $@ $^
test-multi-statement:test_multi_statement.c testlib.c
	gcc -o $@ $^
test-log-before-shutdown:test_log_before_shutdown.c testlib.c
	gcc -o $@ $^
test-log-after-shutdown:test_log_after_shutdown.c testlib.c
	gcc -o $@ $^
test-save-before-shutdown:test_save_before_shutdown.c testlib.c
	gcc -o $@ $^
test-save-after-shutdown:test_save_after_shutdown.c testlib.c
	gcc -o $@ $^
test-peer:test_peer.c testlib.c
	gcc -o $@ $^
test-perf:test_perf.c testlib.c
	gcc -o $@ $^
clean:
	rm -r test-fundmental test-insert-blog test-get-blog test-multi-statement test-log-before-shutdown test-log-after-shutdown test-save-before-shutdown test-save-after-shutdown test-peer test-perf