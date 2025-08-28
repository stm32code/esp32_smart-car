#include <Arduino.h>
#include <WiFi.h>
#include "PubSubClient.h"
#include <ArduinoJson.h>
#include "im948_CMD.h"
#include <HardwareSerial.h>
// 创建一个 JSON 文档对象，用于存储和解析数据
DynamicJsonDocument doc(1024);

/*定义端口 IN1等为驱动上的，R1等为寻外寻迹.
IN1 = 13, IN2 = 12,ENA = 18,左前轮
IN3 = 14, IN4 = 27,ENB = 19,右前轮
IN5 = 26, IN6 = 25,ENC = 21,左后轮
IN7 = 33, IN8 = 32,END = 22,右后轮
*/
int IN1 = 13, IN2 = 12, IN3 = 14, IN4 = 27, IN5 = 26, IN6 = 25, IN7 = 33, IN8 = 32, ENA = 18, ENB = 19, ENC = 21, END = 22;
int La, Lb, Ra, Rb, Centre;
int val = 0;

// WiFi 配置
const char *ssid = "chuangxin616";      // WiFi名称
const char *pwd = "kejishijianxiehui";  // WiFi密码

// MQTT 服务器配置
const char *mqtt_server = "7K16YQHYCK.iotcloud.tencentdevices.com";                                        // MQTT服务器地址
const char *mqtt_username = "7K16YQHYCKesp32;12010126;44c81;1720713600";                                   // MQTT用户名
const char *mqtt_userpwd = "1f7d7a0567a2a53d41d84cb30293c80f574f29abf345705cbe55148778c10e82;hmacsha256";  // MQTT密码
const char *mqtt_clientid = "7K16YQHYCKesp32";                                                             // MQTT客户端ID
const char *mqtt_pub_topic = "$thing/up/property/7K16YQHYCK/esp32";                                        // MQTT发布主题
const char *mqtt_sub_topic = "$thing/down/property/7K16YQHYCK/esp32";                                      // MQTT订阅主题

//设备状态信息
//功能开关
int go_back = 0;     //-1后退 0不动 1前进
int left_right = 0;  //-1左转 0不动 1右转
int direction = 0;   //方向
float juli = 0;      //行驶距离
float speed = 0;     //速度
float AAA = 0;       //加速度
float jingdu = 0;    //经度
float weidu = 0;     //纬度
float T = 0.000012;


int j_1 = 0;
int j2 = 0;
int j3 = 0;
int j4 = 0;
int j5 = 0;

int w1 = 0;
int w2 = 0;
int w3 = 0;
int w4 = 0;
int w5 = 0;
int w6 = 0;

int q;
int w;
// longitudeStr 经度
// latitudeStr 纬度

// 上报数据的 JSON 模板
#define REPORT_DATA_TEMPLATE "{\"method\":\"report\",\"clientToken\":\"00000001\",\"params\":{\"direction\":%d,\"speed\":%f,\"AAA\":%f,\"jingdu\":%f,\"juli\":%f,\"weidu\":%f}}"

WiFiClient espClient;                // 创建一个 WiFi 客户端对象
PubSubClient mqttclient(espClient);  // 创建一个 MQTT 客户端对象
long lastMsg = 0;                    // 用于定时上报数据
char report_buf[1024];               // 存储上报数据的缓冲区

// MQTT 消息回调函数，处理接收到的消息
void callback(char *topic, byte *payload, unsigned int length) {
  
}

// 设置 WiFi 连接
void setup_wifi() {
 

void setup() {
  search_init();
  Serial.begin(115200);
  Serial2.begin(115200);
  Dbp("--- IM948 ESP32 test start V1.03 ---\r\n");

  // 唤醒传感器，并配置好传感器工作参数，然后开启主动上报---------------
  Cmd_03();  // 2 唤醒传感器
  /**
       * 设置设备参数
     * @param accStill    惯导-静止状态加速度阀值 单位dm/s?
     * @param stillToZero 惯导-静止归零速度(单位cm/s) 0:不归零 255:立即归零
     * @param moveToZero  惯导-动态归零速度(单位cm/s) 0:不归零
     * @param isCompassOn 1=需开启磁场 0=需关闭磁场
     * @param barometerFilter 气压计的滤波等级[取值0-3],数值越大越平稳但实时性越差
     * @param reportHz 数据主动上报的传输帧率[取值0-250HZ], 0表示0.5HZ
     * @param gyroFilter    陀螺仪滤波系数[取值0-2],数值越大越平稳但实时性越差
     * @param accFilter     加速计滤波系数[取值0-4],数值越大越平稳但实时性越差
     * @param compassFilter 磁力计滤波系数[取值0-9],数值越大越平稳但实时性越差
     * @param Cmd_ReportTag 功能订阅标识
     */
  Cmd_12(5, 255, 0, 0, 3, 2, 2, 4, 9, 0x240);  // 7 设置设备参数(内容1)
  Cmd_19();                                    // 4 开启数据主动上报

  setup_wifi();

  // 设置 MQTT 客户端参数
  mqttclient.setServer(mqtt_server, 1883);
  mqttclient.setCallback(callback);
  mqttclient.setKeepAlive(65535);
  // 连接到 MQTT 服务器
  while (!mqttclient.connect(mqtt_clientid, mqtt_username, mqtt_userpwd)) {
    Serial.println("mqtt 连接失败，重新连接");
    delay(2000);
  }
  Serial.println("mqtt 连接成功!");
  // 订阅主题
  boolean ret = mqttclient.subscribe(mqtt_sub_topic);
  if (ret != true) {
    Serial.printf("mqtt 订阅主题 [%s] 失败\n", mqtt_sub_topic);
  }
  Serial.printf("mqtt 订阅主题 [%s] 成功\n", mqtt_sub_topic);
}

void loop() {
 
  car();
}


void sudu_juli() {
  speed = speed + AAA * T;
  juli = juli + speed * T + AAA * T * T / 2;
}
void IM() {
 
}
void jiesuan() {
   
 
}
void car() {
  
  if (go_back == 0 && left_right == 0) {
    stop();
    // Serial.print("停车");
  }
}

void search_init() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(IN5, OUTPUT);
  pinMode(IN6, OUTPUT);
  pinMode(IN7, OUTPUT);
  pinMode(IN8, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(ENC, OUTPUT);
  pinMode(END, OUTPUT);
  ledcSetup(4, 1000, 8);  //打开pwm最大值2的8次256
  ledcSetup(5, 1000, 8);  //打开pwm
  ledcSetup(6, 1000, 8);
  ledcSetup(7, 1000, 8);
  ledcAttachPin(ENA, 4);
  ledcAttachPin(ENB, 5);
  ledcAttachPin(ENC, 6);
  ledcAttachPin(END, 7);
}

void stop() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  digitalWrite(IN5, HIGH);
  digitalWrite(IN6, LOW);
  digitalWrite(IN7, HIGH);
  digitalWrite(IN8, LOW);
  ledcWrite(4, 0);
  ledcWrite(5, 0);
  ledcWrite(6, 0);
  ledcWrite(7, 0);
}
void back() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  digitalWrite(IN5, LOW);
  digitalWrite(IN6, HIGH);
  digitalWrite(IN7, LOW);
  digitalWrite(IN8, HIGH);
  ledcWrite(4, 80);
  ledcWrite(5, 80);
  ledcWrite(6, 80);
  ledcWrite(7, 80);
}
void straight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  digitalWrite(IN5, HIGH);
  digitalWrite(IN6, LOW);
  digitalWrite(IN7, HIGH);
  digitalWrite(IN8, LOW);
  ledcWrite(4, 80);
  ledcWrite(5, 80);
  ledcWrite(6, 80);
  ledcWrite(7, 80);
}
void left() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  digitalWrite(IN5, LOW);
  digitalWrite(IN6, HIGH);
  digitalWrite(IN7, HIGH);
  digitalWrite(IN8, LOW);
  ledcWrite(4, 80);
  ledcWrite(5, 80);
  ledcWrite(6, 80);
  ledcWrite(7, 80);
}
void right() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  digitalWrite(IN5, HIGH);
  digitalWrite(IN6, LOW);
  digitalWrite(IN7, LOW);
  digitalWrite(IN8, HIGH);
  ledcWrite(4, 80);
  ledcWrite(5, 80);
  ledcWrite(6, 80);
  ledcWrite(7, 80);
}

void straightturnleft() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  digitalWrite(IN5, HIGH);
  digitalWrite(IN6, LOW);
  digitalWrite(IN7, HIGH);
  digitalWrite(IN8, LOW);
  ledcWrite(4, 150);
  ledcWrite(5, 50);
  ledcWrite(6, 150);
  ledcWrite(7, 50);
}
void straightturnright() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  digitalWrite(IN5, HIGH);
  digitalWrite(IN6, LOW);
  digitalWrite(IN7, HIGH);
  digitalWrite(IN8, LOW);
  ledcWrite(4, 50);
  ledcWrite(5, 150);
  ledcWrite(6, 50);
  ledcWrite(7, 150);
}
void turnleft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  digitalWrite(IN5, HIGH);
  digitalWrite(IN6, LOW);
  digitalWrite(IN7, LOW);
  digitalWrite(IN8, HIGH);
  ledcWrite(4, 80);
  ledcWrite(5, 80);
  ledcWrite(6, 80);
  ledcWrite(7, 80);
}
void turnright() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  digitalWrite(IN5, LOW);
  digitalWrite(IN6, HIGH);
  digitalWrite(IN7, HIGH);
  digitalWrite(IN8, LOW);
  ledcWrite(4, 80);
  ledcWrite(5, 80);
  ledcWrite(6, 80);
  ledcWrite(7, 80);
}

void parseGPS(const String &gpsData, char a[], char b[]) {
  // 查找逗号的位置
  int commaIndex = gpsData.indexOf(',');

  // 检查数据是否以$GNGGA开头
  if (gpsData.startsWith("$GNGGA") && commaIndex != -1) {
    // 找到第一个逗号后的位置
    int commaIndex2 = gpsData.indexOf(',', commaIndex + 1);

    // 找到第二个逗号后的位置
    int commaIndex3 = gpsData.indexOf(',', commaIndex2 + 1);

    // 找到第三个逗号后的位置
    int commaIndex4 = gpsData.indexOf(',', commaIndex3 + 1);
    // 找到第四个逗号后的位置
    int commaIndex5 = gpsData.indexOf(',', commaIndex4 + 1);
    // 提取纬度和经度字符串
    String latitudeStr = gpsData.substring(commaIndex2 + 1, commaIndex3);
    String longitudeStr = gpsData.substring(commaIndex4 + 1, commaIndex5);

    // 将纬度和经度字符串拆分为单个字符并存储在数组中
    latitudeStr.toCharArray(a, latitudeStr.length() + 1);
    longitudeStr.toCharArray(b, longitudeStr.length() + 1);
  }
}
