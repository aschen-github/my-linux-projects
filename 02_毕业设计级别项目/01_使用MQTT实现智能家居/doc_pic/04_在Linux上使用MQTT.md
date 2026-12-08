# 在Linux上使用MQTT

参考资料：

* kawaii-mqtt源码：

  * 作者发布源码：https://github.com/jiejieTop/mqttclient
  * 大牛维护的：https://github.com/longtengmcu/kawaii-mqtt

* 博客

  * 作者博客：

    * [你不得不看的图文并茂的MQTT协议通信过程！！！](https://jiejie.blog.csdn.net/article/details/106737995?spm=1001.2014.3001.5502)
    * [MQTT协议简介及协议原理](https://jiejie.blog.csdn.net/article/details/106732811?spm=1001.2014.3001.5502)
    * [mqttclient设计与实现方式](https://blog.csdn.net/jiejiemcu/article/details/106773181?spm=1001.2014.3001.5501)
  * 大牛笔记：
    * [记一次解决MQTT软件包内存泄露的心路历程](https://python.iitter.com/other/90280.html)
* APP
  * https://mosquitto.org/download/
  * https://mqttx.app/zh
  
  

## 1. 在Ubuntu中使用MQTT

### 1.1 编译程序



### 1.2 运行程序

可以使用iot.100ask.net，也可以自己启动mqtt broker。

#### 1.2.1 在电脑上启动MQTT Broker

* 在PC上启动MQTT Broker：使用DOS命令行，进入mosquitto-2.0.14-install-windows-x64的安装目录

  * 修改配置文件mosquitto.conf，如下修改：

    ```shell
    # listener port-number [ip address/host name/unix socket path]
    listener 1883
    
    allow_anonymous true
    ```

  * 启动MQTT Broker：

  ```shell
  cd  "c:\Program Files\mosquitto"
  .\mosquitto.exe -c mosquitto.conf -v
  ```

  ![image-20220224164017462](pic/25_mosquitto.png)

  在下面的实验中，无论是使用MQTTX还是使用mosquitto_pub/mosquitto_sub，都要保持mosquitto.exe在运行。



* 修改`mqttclient\test\emqx\test.c`里的服务器IP
  ![image-20220601213348580](pic/26_use_host.png)







## 2. 在开发板上中使用MQTT

### 2.1 交叉编译MQTT

参考文章：`https://blog.csdn.net/whahu1989/article/details/104114515`


* 创建文件`arm-linux.cmake`，内容如下：

  ```shell
  set(CMAKE_SYSTEM_NAME Linux)
  set(CMAKE_C_COMPILER arm-buildroot-linux-gnueabihf-gcc)
  set(CMAKE_CXX_COMPILER arm-buildroot-linux-gnueabihf-g++)
  ```
* 使用`CMAKE_TOOLCHAIN_FILE`指定工具链：

  ```shll
  cmake  /patch/or/file  -DCMAKE_TOOLCHAIN_FILE=arm-linux.cmake
  ```




实际操作：

```shell
// 1. 创建文件
$ cat arm-linux.cmake
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_C_COMPILER arm-buildroot-linux-gnueabihf-gcc)
set(CMAKE_CXX_COMPILER arm-buildroot-linux-gnueabihf-g++)

// 2. 修改build.sh
cmake .. "-DCMAKE_TOOLCHAIN_FILE=../arm-linux.cmake"

// 3. 执行
./build.sh

// 4. 编译库，得到：./libmqttclient/lib/libmqttclient.so
./make-libmqttclient.sh
```



怎么使用MQTT？有三种方法：

* 方法1：修改MQTT源码，然后重新执行`./build.sh`
* 方法2：使用库
* 方法3：把MQTT源码放入自己的工程



### 2.2 方法1:修改MQTT源码



### 2.3 方法2:使用库

![image-20220615201100091](pic/27_use_lib.png)



### 2.4 方法3:把MQTT源码放入自己的工程

需要有这些基础：

![image-20220615203443210](pic/28_gcc_make.png)



作业：调通这个程序

![image-20220615205427794](pic/29_mqtt_work.png)





## 3. 后续计划

* 添加传感器：一线接口、I2C、SPI
* 使用阿里云：用户名、加密





