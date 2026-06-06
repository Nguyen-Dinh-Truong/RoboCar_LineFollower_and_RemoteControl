#include <PS2X_lib.h>
#include <Servo.h>

// Khai báo PS2
PS2X ps2x;
int error;
#define PS2_DAT A3
#define PS2_CMD A2
#define PS2_SEL A1
#define PS2_CLK A0

// Khai báo động cơ
int in1 = 4, in2 = 5, e = 3;
int in3 = 7, in4 = 8, e2 = 6;

// Lazer
int lazer = 2;

// Servo
Servo servo1, servo2, servo3, servo4, servo5;
int goc1 = 0, goc2 = 40, goc3 = 90, goc4 = 20, goc5 = 18;
int xuong = 180;

int state = 0;
int state2 = 0;
int toc_do = 180;
int t = 255;
int laz = 0;
int st = 1;

int r1_press_count = 0;

unsigned long lastServoUpdate = 0;
const unsigned long servoInterval = 500;

void setup() {
  pinMode(in1, OUTPUT); pinMode(in2, OUTPUT); pinMode(e, OUTPUT);
  pinMode(in3, OUTPUT); pinMode(in4, OUTPUT); pinMode(e2, OUTPUT);
  pinMode(lazer, HIGH);

  servo1.attach(9);
  servo2.attach(11);
  servo3.attach(13);
  servo1.write(goc1);
  servo2.write(goc2);
  servo3.write(goc3);
  servo4.attach(12);
  servo4.write(goc4);
  servo5.attach(10);
  servo5.write(goc5);

  Serial.begin(9600);
  error = ps2x.config_gamepad(PS2_CLK, PS2_CMD, PS2_SEL, PS2_DAT);
  if (error == 0)
    Serial.println("PS2 OK");
  else
    Serial.println("Lỗi kết nối PS2");
}

void loop() {
  ps2x.read_gamepad(false, 0);

  // Nút X (green) bật/tắt chế độ servo
  if (ps2x.ButtonPressed(PSB_GREEN) && state2 == 0) {
    state = !state;
    if (state == 0) {
      // Tắt state: trả về mặc định
      goc3 = 90;
      servo3.write(goc3);
      while (goc2 > 42){
        goc2 -= 4;
        servo2.write(goc2);
        delay(40);
      }
      goc2 = 40;
      servo2.write(goc2);
      delay(200);
      t = 255;
      toc_do = 180;
    } else {
      // Bật state: giảm tốc độ
      if (goc2 < 120) {
        while (goc2 < 120){
          goc2 += 4;
          servo2.write(goc2);
          delay(40);
        }
      }
      t = 60;
      toc_do = 100;
    }
  }

  if (ps2x.ButtonPressed(PSB_BLUE) && state == 0) {
    state2 = !state2;
    if (state2 == 0) {
      // Tắt state: trả về mặc định
      goc2 = 40;
      servo2.write(goc2);
      goc1 = 0;
      servo1.write(goc1);
      while (goc3 < 88){
        goc3 += 4;
        servo3.write(goc3);
        delay(40);
      }
      goc3 = 90;
      servo3.write(goc3);
      delay(200);
      t = 255;
      toc_do = 180;
    } else {
      // Bật state: giảm tốc độ
      if (goc3 > 40) {
        for (int i=16; i>1; i--){
          goc3 -= 5;
          servo3.write(goc3);
          delay(40);
        }
      }
      goc2 = 18;
      servo2.write(goc2);
      t = 60;
      toc_do = 100;
    }
  }

  // Luôn điều khiển xe
  int ly = ps2x.Analog(PSS_LY);
  if (ly < 100) {
    tien(t);
  } else if (ly > 150) {
    lui(toc_do);
  } else {
    dung();
  }

  int rx = ps2x.Analog(PSS_RX);
  if (rx < 100) {
    xoaytrai(140);
  } else if (rx > 150) {
    xoayphai(140);
  }

  // Chỉ điều khiển tay nếu state bật
  if (state == 1) {
    if (ps2x.Button(PSB_PAD_UP)) {
      if (goc2 > 120) {
        goc2--;
        servo2.write(goc2);
        delay(15);
      }
    }
    if (ps2x.Button(PSB_PAD_DOWN)) {
      if (goc2 < xuong && goc2 >= 120) {
        goc2++;
        servo2.write(goc2);
        delay(15);
      }
    }
    if (ps2x.Button(PSB_PAD_RIGHT)) {
      if (goc3 > 50 && goc2 >= 120) {
        goc3--;
        servo3.write(goc3);
        delay(15);
      }
    }
    if (ps2x.Button(PSB_PAD_LEFT)) {
      if (goc3 < 130 && goc2 >= 120) {
        goc3++;
        servo3.write(goc3);
        delay(15);
      }
    }
  }

  if (state2 == 1) {
    if (ps2x.Button(PSB_PAD_DOWN)) {
      if (goc2 > 9) {
        goc2--;
        servo2.write(goc2);
        delay(15);
      }
    }
    if (ps2x.Button(PSB_PAD_UP)) {
      if (goc2 < 30) {
        goc2++;
        servo2.write(goc2);
        delay(15);
      }
    }
    if (ps2x.Button(PSB_PAD_RIGHT)) {
      if (goc3 > 0 && goc2 <= 30) {
        goc3--;
        servo3.write(goc3);
        delay(15);
      }
    }
    if (ps2x.Button(PSB_PAD_LEFT)) {
      if (goc3 < 70 && goc2 <= 30) {
        goc3++;
        servo3.write(goc3);
        delay(15);
      }
    }
    if (ps2x.ButtonPressed(PSB_R1)) {
      goc1 = 140;
      servo1.write(goc1);
      delay(1000);
    }
    if (ps2x.ButtonPressed(PSB_L1)) {
      goc1 = 0;
      servo1.write(goc1);
    }
  }

  if (ps2x.ButtonPressed(PSB_PINK)) {
    laz = !laz;
    if (laz == 0){
      digitalWrite(lazer, LOW);
    } else {
      digitalWrite(lazer, HIGH);
    }
  }

  if (ps2x.ButtonPressed(PSB_RED)) {
    for (int i=20; i<=140; i++){
      servo4.write(i);
      delay(25);
    }
    delay(800);
    servo4.write(20);
    delay(800);
  }

  if (ps2x.ButtonPressed(PSB_R1) && goc2 == 40 && goc3 == 90) {
    goc1 = 140;
    servo1.write(goc1);
    delay(1000);
    }

  if (ps2x.ButtonPressed(PSB_L1) && goc2 == 40 && goc3 == 90) {
    goc1 = 0;
    servo1.write(goc1);
    delay(1000);
  }

  if (ps2x.Button(PSB_L2)) {
    if (goc5 < 30){
      goc5++;
      servo5.write(goc5);
      delay(20);
    }
  }

  if (ps2x.Button(PSB_R2)) {
    if (goc5 > 0){
      goc5--;
      servo5.write(goc5);
      delay(20);
    }
  }

  // Cập nhật góc giữ servo định kỳ
  if (millis() - lastServoUpdate >= servoInterval) {
    servo1.write(goc1);
    servo2.write(goc2);
    servo3.write(goc3);
    lastServoUpdate = millis();
  }
}

// Các hàm điều khiển động cơ
void tien(int s) {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW); analogWrite(e, s);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW); analogWrite(e2, s);
}

void lui(int s) {
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH); analogWrite(e, s);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH); analogWrite(e2, s);
}

void dung() {
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
}

void xoaytrai(int s) {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW); analogWrite(e, s);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH); analogWrite(e2, s);
}

void xoayphai(int s) {
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH); analogWrite(e, s);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW); analogWrite(e2, s);
}
