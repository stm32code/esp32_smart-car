#define LED 2   //板载LED在第2脚

void setup() {
  // put your setup code here, to run once:
  pinMode(LED, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(LED,HIGH); //高电平
  delay(1000);            //等待1000毫秒
  digitalWrite(LED, LOW); //低电平
  delay(1000);            //等待1000毫秒
}
