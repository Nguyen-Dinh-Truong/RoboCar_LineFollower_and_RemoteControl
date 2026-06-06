#include <NewPing.h> 

#define TRIG_PIN 2
#define ECHO_PIN 3
#define MAX_DISTANCE 50

NewPing sonar(TRIG_PIN, ECHO_PIN, MAX_DISTANCE);

#define m1 10 
#define m2 9  
#define m3 8  
#define m4 7  
#define e1 11 
#define e2 6 

#define ir1 A4
#define ir2 A3
#define ir3 A2
#define ir4 A1
#define ir5 A0

const int switchPin = 13;

void dithang(int s){
  analogWrite(e1, s);
  analogWrite(e2, s+5);
  digitalWrite(m1, HIGH);
  digitalWrite(m2, LOW);
  digitalWrite(m3, HIGH);
  digitalWrite(m4, LOW);
}

void dilui(int s){
  analogWrite(e1, s);
  analogWrite(e2, s);
  digitalWrite(m1, LOW);
  digitalWrite(m2, HIGH);
  digitalWrite(m3, LOW);
  digitalWrite(m4, HIGH);
}

void t_trai(int s){
  analogWrite(e1, s);
  digitalWrite(m1, HIGH);
  digitalWrite(m2, LOW);
  digitalWrite(m3, LOW);
  digitalWrite(m4, LOW);
}

void trai(int s){
  analogWrite(e1, s);
  analogWrite(e2, 210);
  digitalWrite(m1, HIGH);
  digitalWrite(m2, LOW);
  digitalWrite(m3, LOW);
  digitalWrite(m4, HIGH);
}

void t_phai(int s){
  analogWrite(e2, s);
  digitalWrite(m1, LOW);
  digitalWrite(m2, LOW);
  digitalWrite(m3, HIGH);
  digitalWrite(m4, LOW);
}

void phai(int s){
  analogWrite(e1, 220);
  analogWrite(e2, s);
  digitalWrite(m1, LOW);
  digitalWrite(m2, HIGH);
  digitalWrite(m3, HIGH);
  digitalWrite(m4, LOW);
} 
int t = 75;
int l = 210;

unsigned long lastPingTime = 0;
const unsigned long pingInterval = 50;

bool dangXuLyVatCan = false;
unsigned long thoiGianBatDauXuLy = 0;
unsigned long thoiGianTangToc = 900;
const unsigned long thoiGianGiamToc = 800;
int soLanGapVatCan = 0;

void xuLyVatCan() {
  unsigned long now = millis();

  if (dangXuLyVatCan) {
    unsigned long daTruoc = now - thoiGianBatDauXuLy;

    if (daTruoc < thoiGianGiamToc) {
      dithang(70);
    } else if (daTruoc < thoiGianGiamToc + thoiGianTangToc) {
      dithang(l);
    } else {
      dangXuLyVatCan = false;
    }
    return;
  }

  if (soLanGapVatCan < 2 && (now - lastPingTime >= pingInterval)) {
    lastPingTime = now;
    int distance = sonar.ping_cm();
    if (distance > 0 && distance < 5) {
      Serial.print("Gặp vật cản lần ");
      Serial.println(soLanGapVatCan);      

      dangXuLyVatCan = true;
      thoiGianBatDauXuLy = now;
    }
  }
}


// Biến timer thay thế delay
bool dangChoTimer = false;
unsigned long thoiGianChoBatDau = 0;
unsigned long thoiGianChoMucTieu = 0;
void (*hamHanhDongDangCho)() = NULL;

int c = 1;
int d = 0;

void setup() {
  Serial.begin(9600);
  pinMode(m1, OUTPUT);
  pinMode(m2, OUTPUT);
  pinMode(m3, OUTPUT);
  pinMode(m4, OUTPUT);
  pinMode(e1, OUTPUT);
  pinMode(e2, OUTPUT);
  
  pinMode(ir1, INPUT);
  pinMode(ir2, INPUT);
  pinMode(ir3, INPUT);
  pinMode(ir4, INPUT);
  pinMode(ir5, INPUT);

  pinMode(switchPin, INPUT_PULLUP);
}

int tr = 205;
int p = 210;
void loop() {
  int s1 = digitalRead(ir1);  
  int s2 = digitalRead(ir2); 
  int s3 = digitalRead(ir3); 
  int s4 = digitalRead(ir4);  
  int s5 = digitalRead(ir5);

  if (digitalRead(switchPin) == LOW) {
    Serial.println("Công tắc ĐƯỢC NHẤN");
    delay(800);
    c = 0;
  }

  xuLyVatCan();
  if (dangXuLyVatCan) return;

  // Dừng robot nếu mất line
  if((s1 == 0) && (s2 == 0) && (s3 == 0) && (s4 == 0) && (s5 == 0)) {
    dangChoTimer = false;
    digitalWrite(m1, LOW);
    digitalWrite(m2, LOW);
    digitalWrite(m3, LOW);
    digitalWrite(m4, LOW);
    analogWrite(e1, 0);
    analogWrite(e2, 0);
    c = 1;
    return;
  }

  // Đang chạy timer thì tiếp tục thực hiện hành động
  if (dangChoTimer) {
    if (millis() - thoiGianChoBatDau >= thoiGianChoMucTieu) {
      dangChoTimer = false;
    } else {
      if (hamHanhDongDangCho != NULL) hamHanhDongDangCho();
      return;
    }
  }

  if((s1 == 1) && (s2 == 1) && (s3 == 0) && (s4 == 1) && (s5 == 1) && (c == 0)) {
    dithang(t);
  }

  else if((s1 == 1) && (s2 == 0) && (s3 == 1) && (s4 == 1) && (s5 == 1) && (c == 0)) {
    t_trai(155);
  }

  else if((s1 == 0) && (s2 == 1) && (s3 == 1) && (s4 == 1) && (s5 == 1) && (c == 0)) {
    hamHanhDongDangCho = [](){ trai(195); };
    hamHanhDongDangCho();
    dangChoTimer = true;
    thoiGianChoBatDau = millis();
    thoiGianChoMucTieu = 90;
  }

  else if((s1 == 1) && (s2 == 1) && (s3 == 1) && (s4 == 0) && (s5 == 1) && (c == 0)) {
    t_phai(155);
  }

  else if((s1 == 1) && (s2 == 0) && (s3 == 0) && (s4 == 1) && (s5 == 1) && (c == 0)) {
    t_trai(155);
  }

  else if((s1 == 1) && (s2 == 1) && (s3 == 0) && (s4 == 0) && (s5 == 1) && (c == 0)) {
    t_phai(155);
  }

  else if((s1 == 1) && (s2 == 1) && (s3 == 1) && (s4 == 1) && (s5 == 0) && (c == 0)) {
    hamHanhDongDangCho = [](){ phai(205); };
    hamHanhDongDangCho();
    dangChoTimer = true;
    thoiGianChoBatDau = millis();
    thoiGianChoMucTieu = 90;
  }

  else if((s1 == 0) && (s2 == 0) && (s3 == 1) && (s4 == 1) && (s5 == 1) && (c == 0)) {
    hamHanhDongDangCho = [](){ trai(tr); };
    hamHanhDongDangCho();
    dangChoTimer = true;
    thoiGianChoBatDau = millis();
    thoiGianChoMucTieu = 90;
  }

  else if((s1 == 1) && (s2 == 1) && (s3 == 1) && (s4 == 0) && (s5 == 0) && (c == 0)) {
    hamHanhDongDangCho = [](){ phai(p); };
    hamHanhDongDangCho();
    dangChoTimer = true;
    thoiGianChoBatDau = millis();
    thoiGianChoMucTieu = 90;
  }

  else if((s1 == 0) && (s2 == 0) && (s3 == 0) && (s4 == 1) && (s5 == 1) && (c == 0)) {
    hamHanhDongDangCho = [](){ trai(tr); };
    hamHanhDongDangCho();
    dangChoTimer = true;
    thoiGianChoBatDau = millis();
    thoiGianChoMucTieu = 90;
  }

  else if((s1 == 1) && (s2 == 1) && (s3 == 0) && (s4 == 0) && (s5 == 0) && (c == 0)) {
    hamHanhDongDangCho = [](){ phai(p); };
    hamHanhDongDangCho();
    dangChoTimer = true;
    thoiGianChoBatDau = millis();
    thoiGianChoMucTieu = 90;
  }

  else if((s1 == 0) && (s2 == 0) && (s3 == 0) && (s4 == 0) && (s5 == 1) && (c == 0)) {
    hamHanhDongDangCho = [](){ trai(tr); };
    hamHanhDongDangCho();
    dangChoTimer = true;
    thoiGianChoBatDau = millis();
    thoiGianChoMucTieu = 90;
  }

  else if((s1 == 1) && (s2 == 0) && (s3 == 0) && (s4 == 0) && (s5 == 0) && (c == 0)) {
    hamHanhDongDangCho = [](){ phai(p); };
    hamHanhDongDangCho();
    dangChoTimer = true;
    thoiGianChoBatDau = millis();
    thoiGianChoMucTieu = 90;
  }
}

