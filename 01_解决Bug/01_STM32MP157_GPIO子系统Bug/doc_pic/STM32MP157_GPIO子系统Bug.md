# STM32MP157_GPIO子系统Bug

* GIT仓库: download.100ask.net

  ```shell
  https://e.coding.net/weidongshan/projects/doc_and_source_for_projects.git
  ```

* 位置
  ![image-20220402142856792](pic/01_git_addr.png)

## 1. 故障现象

* 名称：无法通过sysfs操作STM32MP157的GPIOA13引脚

* 现象：设置GPIOA13输出高电平，但是查看调试信息，发现它仍然是输出低电平("out lo")

  ```shell
  # echo 13 > /sys/class/gpio/export
  # echo out > /sys/class/gpio/gpio13/direction
  # echo 1 > /sys/class/gpio/gpio13/value
  # mount -t debugfs none /sys/kernel/debug
  # cat /sys/kernel/debug/gpio
  gpiochip0: GPIOs 0-15, parent: platform/soc:pin-controller@50002000, GPIOA:
   gpio-13  (                    |sysfs               ) out lo
  ```

* 时间：4月2号，本周六，下午3点，直播解决这个Bug

* 网站：B站，韦东山

* **注意**：

  * 我们没有事先彩排
  * 现场尝试使用各类办法解决这个Bug
* 当天不一定能解决这个问题
  * 但是你能学习到更多调试方法

## 2. 调试

```shell
devmem 0x50000a28 32 1; devmem 0x50002000 32
devmem 0x50000a28 32 1; devmem 0x50002004 32
```



寄存器级别的调试：

* 步骤1：直接读寄存器，用devmem命令
* 步骤2：发现读寄存器得到的都是0，可能是时钟未使能



借助sysfs的调试信息：

```shell
// 查看GPIO电平、方向
cat /sys/kernel/debug/gpio
 gpio-10  (                    |heartbeat           ) out lo

// 查看引脚配置信息
cat /sys/kernel/debug/pinctrl/soc\:pin-controller\@50002000/pinconf-pins
pin 10 (PA10): output - low - push pull - floating - low speed
pin 11 (PA11): alternate 6 (UART4_RX) - push pull - floating - low speed
pin 12 (PA12): alternate 6 (UART4_TX) - push pull - floating - low speed
pin 13 (PA13): output - high - open drain - floating - very high speed
```



