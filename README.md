### 编译步骤
拉取子模块
```
git submodule update --init
```
编译程序
```
make
```

### 测试方法
启动服务器(9999部分是端口号)
```
./bin/kvstore 9999
```
testlib.c中设置服务器ip和port

基本功能测试
```
./test-fundmental
```
博客插入(./blog是博客文件位置，第一行为博客标题)
```
./test-insert-blog ./blog
```
博客获取(C++简介是博客标题)
```
./test-get-blog C++简介
```
多语句
```
./test-multi-statement
```
增量持久化
```
./test-log-before-shutdown
kill
./test-log-after-shutdown
```
全量持久化
```
./test-save-before-shutdown
kill
./test-save-after-shutdown
```
主从同步
```
./bin/kvstore servant_port 1 master_ip master_port // 运行从机
./test-peer // test_peer.c中设置从机的ip和port 
```