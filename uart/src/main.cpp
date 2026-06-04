#include <Arduino.h>

#define RX2 16
#define TX2 17
const String PASSWORD[] = {"<PASSWORD>", "<PASSWORD>"};
const int PASS_LEN = sizeof(PASSWORD) / sizeof(PASSWORD[0]);
int step = 0;
// put function declarations here:
int myFunction(int, int);

void setup() {
  // put your setup code here, to run once:
  //int result = myFunction(2, 3);
  Serial2.begin(115200, SERIAL_8N1, RX2, TX2);
  Serial2.println("Hello World!");
}

void loop() {
    // 等待用户输入一行（以换行结尾）
    if (Serial2.available()) {
        String input = Serial2.readStringUntil('\n');
        input.trim();  // 去掉首尾空白和换行

        if (input.length() == 0) return;

        Serial.print("Recieve: ");
        Serial.println(input);

        // 检查密码
        if (input == PASSWORD[step]) {
            step++;
            Serial.print("Step: ");
            Serial.print(step);
            Serial.println("Correct");

            if (step >= PASS_LEN) {
                Serial2.println("Unlock!");
                //Serial.println("→ 成功解锁！");
                step = 0;  // 重置
            }
        } else {
            Serial2.println("Wrong");
            //Serial.println("→ 密码错误，重新开始");
            step = 0;  // 从头开始
        }
    }
}
// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}