#include <Arduino.h>

// GPIO 分配：4 个 LED 流水灯
const uint8_t LED_PINS[] = {25, 26, 27, 14};  // LED 连接的 GPIO
const int LED_COUNT = 4;                        // LED 数量
const unsigned long DELAY_MS = 200;             // 流水灯间隔时间（毫秒）

int currentLED = 0;               // 当前点亮的 LED 索引
int direction = 1;                // 方向：1=正向，-1=反向
unsigned long previousTime = 0;   // 上一次切换的时间

// ====== 一次性控制多个 GPIO（类似 STM32 GPIOx->ODR）======

// 所有 LED 对应 GPIO 的位掩码
uint32_t ledMask = 0;

// 一次性点亮指定 LED（其他 LED 全部熄灭）
void ledSet(uint8_t index) {
  GPIO.out_w1tc = ledMask;                    // 先熄灭所有 LED
  GPIO.out_w1ts = (1ULL << LED_PINS[index]);  // 点亮指定 LED
}

// 一次性熄灭所有 LED
void ledClear() {
  GPIO.out_w1tc = ledMask;
}

// 一次性点亮多个 LED（bitmask: 例如 0b0101 点亮第 0 和第 2 个 LED）
void ledSetMultiple(uint8_t bitmask) {
  GPIO.out_w1tc = ledMask;  // 先熄灭所有
  uint32_t setMask = 0;
  for (int i = 0; i < LED_COUNT; i++) {
    if (bitmask & (1 << i)) {
      setMask |= (1ULL << LED_PINS[i]);
    }
  }
  GPIO.out_w1ts = setMask;
}

void setup() {
  // 初始化所有 LED 引脚为输出模式，并构建位掩码
  for (int i = 0; i < LED_COUNT; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    ledMask |= (1ULL << LED_PINS[i]);
  }
  ledClear();  // 初始全部熄灭
}

void loop() {
  // ====== 非阻塞流水灯 ======
  unsigned long currentTime = millis();
  if (currentTime - previousTime >= DELAY_MS) {
    previousTime = currentTime;

    // 熄灭上一个 LED，点亮当前 LED
    ledSet(currentLED);

    // 移动到下一个 LED
    currentLED += direction;

    // 到达边界时反转方向
    if (currentLED >= LED_COUNT - 1) {
      direction = -1;
    } else if (currentLED <= 0) {
      direction = 1;
    }
  }

  // 这里可以继续做其他事情，不会被阻塞
}