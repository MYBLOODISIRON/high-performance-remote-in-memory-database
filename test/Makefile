all:test-fundmental test-insert-blog test-get-blog

test-fundmental:test_fundmental.c testlib.c
	gcc -o test-fundmental test_fundmental.c testlib.c

test-insert-blog:test_insert_blog.c testlib.c
	gcc -o test-insert-blog test_insert_blog.c testlib.c

test-get-blog:test_get_blog.c testlib.c
	gcc -o test-get-blog test_get_blog.c testlib.c

clean:
	rm -r test-fundmental test-insert-blog test-get-blog