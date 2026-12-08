# 02_MQTT框架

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

## 1. MQTT概述

### 1.1 形象地理解三个角色

MQTT通信模型示意图如下：

![image-20220223165716793](pic/01_mqtt_block.png)

使用电视台、记者、观众三个角色来类比更容易理解：

* 电视台：在MQTT里被称为服务器(broker)，有如下作用
  * 接受来自客户的网络连接； // 记者/观众连接进电视台
  * 接受客户发布的应用信息； // 接受记者发布的消息
  * 处理来自客户端的订阅和退订请求； // 处理观众的订阅、退订请求
  * 向订阅的客户转发应用程序消息         // 给观众转发记者报道的消息
* 记者和观众都是客户端，记者也可以当观众，观众也可以当记者，有如下作用：
  * 发布信息； // publish，记者
  * 订阅消息；// Subscribe ，观众
  * 退订或删除消息；
  * 断开与服务器连接  

![image-20220223172503318](pic/02_cctv.png)

### 1.2 消息的传递

还是以日常生活为例，提几个问题：

* 观众：我只关心财经新闻，那么只订阅"财经新闻"，不订阅"体育新闻"
* 记者：我是财经记者，我可以发布"财经新闻"，不发布"体育新闻"

这个过程中，引入两个概念：

* 主题(Topic)：是财经类的？还是体育类的？
* 消息(Message)或负载(Playload)：具体的新闻信息



具体的流程是这样的：

* 观众打电话到电视台：connect
* 观众向电视台订阅"财经新闻": Subscribe 某个 Topic
* 记者打电话到电视台：connect
* 记者向电视台发布"财经新闻"：Public某个Topic的某个Playload
* 电视台向"订阅了财经新闻的观众"发布"某条消息"：Public某个Playload给Subscriber

整个过程中，电视台和记者、电视台和观众直接的电话要保存连接状态，还要时不时确认一下：

* 记者要时不时给电视台喊一声"喂"：确保电视台还正常
* 观众要时不时给电视台喊一声"喂"：确保电视台还正常



## 2. 在Windows上体验MQTT

### 2.1 安装APP

安装这2个APP：

![image-20220224163837813](pic/13_apps.png)

### 2.2 启动服务器

使用DOS命令行，进入mosquitto-2.0.14-install-windows-x64的安装目录，执行命令：

```shell
cd  "c:\Program Files\mosquitto"
.\mosquitto.exe -v
```

![image-20220224164017462](pic/14_start_broker.png)

在下面的实验中，无论是使用MQTTX还是使用mosquitto_pub/mosquitto_sub，都要保持mosquitto.exe在运行。



### 2.3 使用MQTTX

#### 2.3.1 建立连接

运行MQTTX后，如下图操作：

![image-20220224164238214](pic/15_create_connect.png)

![image-20220224164453390](pic/16_create_connect2.png)



#### 2.3.2 订阅主题

建立连接后，如下图操作：

![image-20220224164541550](pic/17_subcribe_1.png)

![image-20220224164643934](pic/18_subcribe_2.png)



#### 2.3.3 发布主题

如下操作：

![image-20220224165011262](pic/19_publish_mqttx.png)



### 2.4 使用mosquitto

#### 2.4.1 发布消息

使用DOS命令行，进入mosquitto-2.0.14-install-windows-x64的安装目录，执行命令：

```shell
cd  "c:\Program Files\mosquitto"
.\mosquitto_sub.exe -h 127.0.0.1 -p 1883  -t "100ask"
```

![image-20220224165619509](pic/20_publish_mosquitto.png)



#### 2.4.2 订阅消息
使用DOS命令行，进入mosquitto-2.0.14-install-windows-x64的安装目录，执行命令：

```shell
cd  "c:\Program Files\mosquitto"
.\mosquitto_sub.exe -h 127.0.0.1 -p 1883  -t "100ask"
```

![image-20220224165950047](pic/21_mosquitto_sub.png)



## 3. kawaii-mqtt源码分析

### 3.1 使用

几条代码使用MQTT：

```c
void my_message_handler_t(void* client, message_data_t* msg)
{
}

int main(void)
{
    int err;
    mqtt_client_t *client = NULL;

    err = mqtt_connect(client);

    err = mqtt_subscribe(client, "100ask-topic", QOS0, my_message_handler_t);
    
    while (1);
}
```

![image-20220224153119528](pic/12_use_mqtt.png)





从上述代码中，提2个问题：

![image-20220224102649968](pic/03_questions.png)



答案：

![image-20220224102759847](pic/04_mqtt_thread.png)



### 3.2 kawaii-mqtt内部实现

#### 3.2.1 主要代码

kawaii-mqtt内部处理都是使用mqtt_yield_thread线程来处理：

![image-20220224113320679](pic/06_mqtt_yield_thread.png)

主要函数是mqtt_yield：

![image-20220224113614150](pic/07_mqtt_yield.png)



mqtt_yield里的核心函数是对数据包的处理：mqtt_packet_handle

![image-20220224113825478](pic/08_mqtt_packet_handle.png)



#### 3.2.2 处理函数记录在链表里

mqtt_client结构体里有2个链表：

 ![image-20220224120224072](pic/09_list.png)

MQTT Client向Broker发出某些数据包时，期待得到回应(ACK)：会启动一个定时器。如果定时器超时表示没有收到ACK：

* 要么重发
* 要么出错
* 对于ACK包，一般无需提供处理函数

要订阅某个主题时，MQTT Client会发出SUBCRIBE包，期待得到回应的数据包：SUBACK包。代码如下：

```c
mqtt_subscribe
    msg_handler = mqtt_msg_handler_create(topic_filter, qos, handler);
	rc = mqtt_ack_list_record(c, SUBACK, packet_id, len, msg_handler);
            /* create a ack handler node */
            ack_handler = mqtt_ack_handler_create(c, type, packet_id, payload_len, handler);
				platform_timer_cutdown(&ack_handler->timer, c->mqtt_cmd_timeout); 
			mqtt_list_add_tail(&ack_handler->list, &c->mqtt_ack_handler_list);
```

![image-20220224121637945](pic/10_ack_timer.png)

如果在指定时间里没有收到SUBACK包，那么就会在mqtt_ack_handler_list中删除该handler。

如果收到队列SUBACK包，那么要做两件事：

* 在mqtt_ack_handler_list中删除该handler
* 把该handler放到mqtt_msg_handler_list中：以后收到PUBLISH数据包时这个handler被调用

![image-20220224122334689](pic/11_mqtt_suback_packet_handle.png)



#### 3.2.3 流程图

![image-20220224163752217](pic/05_internal.png)

