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

### 性能数据(qps)
使用系统malloc分配内存
|   | array | hash | rbtree |
|:-:|:-----:|:----:|:------:|
| 1 |11.627156|11.602124|11.661052|
| 2 |11.872568|11.695450|11.873664|
| 3 |11.478421|11.600031|11.558763|

使用自实现内存池
|   | array | hash | rbtree |
|:-:|:-----:|:----:|:------:|
| 1 |11.827010|11.647319|11.792144|
| 2 |11.809164|11.659692|11.854896|
| 3 |11.834320|11.514989|11.573032|

使用jemalloc
|   | array | hash | rbtree |
|:-:|:-----:|:----:|:------:|
| 1 |11.720581|11.921635|11.787202|
| 2 |11.726384|11.705185|11.464968|
| 3 |11.630612|11.629710|11.597639clear|