#include <Servo.h>
#include <EEPROM.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <Adafruit_SSD1306.h>
#include "Logo.h"
#include "servo.h"

#define SCREEN_WIDTH 128  // OLED display width, in pixels
#define SCREEN_HEIGHT 64  // OLED display height, in pixels

#define OLED_SDA 19
#define OLED_SCL 18
#define WHITE SH110X_WHITE
#define BLACK SH110X_BLACK
#define i2c_Address 0x3C  //initialize with the I2C addr 0x3C Typically eBay OLED's

//////////////////////////////////// LCD SH1106G ////////////////////////////////////
// #define OLED_RESET 4     //   QT-PY / XIAO
// Adafruit_SH1106G lcd = Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
//////////////////////////////////// LCD SSD1306 ////////////////////////////////////
#define OLED_RESET -1     //   QT-PY / XIAO
Adafruit_SSD1306 lcd(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

//sensor
#define S0                39
#define S1                40
#define S2                38
#define S3                37
#define OUT               A0
#define PIN_ADC_BUTTON_R  A1
#define PIN_ADC_BUTTON_L  A2
#define led_timer         1
#define led_fr            2
#define led_fl            16
#define led_s0            36
#define led_s1            35
#define led_s2            34
#define led_s3            31
#define led_s4            32
#define led_s5            33
#define led_s6            30
#define led_s7            29
#define led_s8            26
#define led_s9            27
#define led_s10           28
#define led_s11           25
#define led_s12           24
#define led_s13           23
#define PIN_EN_SENSOR     41
#define buzz              17
#define led_encL          7
#define led_encR          5
#define encL              6
#define encR              4

#define PIN_PWM_L         14
#define PIN_MOTOR_L       10
#define PIN_PWM_R         12
#define PIN_MOTOR_R       9
#define PIN_PWM_FAN       15
#define PIN_MOTOR_FAN     11

#define PID_0 0
#define PID_1 1
#define PID_2 2
#define PID_3 3
#define PID_4 4
#define PID_5 5

#define CP_0 0
#define CP_1 1
#define CP_2 2
#define CP_3 3
#define CP_4 4
#define CP_5 5
#define NUM_CP 6

#define next step()
#define HITAM 0
#define hitam 0
#define BLACK 0
#define black 0
#define PUTIH 1
#define putih 1
#define WHITE 1
#define white 1
#define OFF   0
#define ON    1
#define X16R  0
#define X25R  1
#define full  0
#define FULL  0
#define front 1
#define FRONT 1

#define mazesolving   0
#define transporter   1
#define fire_fighting 2

#define ss1         10
#define ss2         11
#define ss3         12
#define ss4         13
#define ss5         14
#define ss6         15
#define ss7         16
#define ss8         17
#define ss9         18
#define ss10        19
#define ss11        20
#define ss12        21
#define ss13        22
#define ss14        23

#define sl1         24
#define sl          25
#define sl2         25
#define sl3         26
#define sl4         27
#define slx         28

#define sr1         29
#define sr          30
#define sr2         30
#define sr3         31
#define sr4         32
#define srx         33

#define sf1         34
#define sf          35
#define sf2         35
#define sf3         36
#define sfx         37
///////////////////////////////////
#define fs1         38
#define fs2         39
#define fs3         40
#define fs4         41
#define fs5         42
#define fs6         43
#define fs7         44
#define fs8         45
#define fs9         46
#define fs10        47
#define fs11        48
#define fs12        49
#define fs13        50
#define fs14        51

#define fl1         52
#define fl          53
#define fl2         53
#define fl3         54
#define fl4         55
#define flx         56

#define fr1         57
#define fr          58
#define fr2         58
#define fr3         59
#define fr4         60
#define frx         61

#define ff1         62
#define ff          63
#define ff2         63
#define ff3         64
#define ffx         65

char buff[100];
char* team_name;
float volt_baterai,volt_stepup,keliling_roda,diameter_roda;
unsigned int adcValue[14],counter_cw[4],btn_adcL, btn_adcR;
bool hasil_sensor[14],sens[4],data_enc[4],data_enc_new[4],Line,motor_type,flag_sensor=0;

byte NUM_PID, sensor_sensivity,sensbelok,SpeedRem,maju_kiri,maju_kanan,mundur_kiri,mundur_kanan,max_turn_speed;
byte mode,set=0,menu=0;
int spd,first_Speed,speed_Throttle,time_Throttle,counter_Throttle=1,flag_start=0,flag_step=0,flag_stop=0;
int spd_ki,spd_ka;
byte range_color,hasil_color=0;
double P=0,D=0,Err=0,lastError=0;
unsigned long lastmillis,lastProcess=0;
int timers=0,period=1,old_time=0,reset_timer,lastmsg_finish;

//Kalibrasi Belok
float belok_kiri,belok_kanan,belok2_kiri,belok2_kanan;

//Error dari garis
int Error,time_error;
bool kondisi_error;

struct dataEEPROM {
  unsigned int LIMIT_VALUE_SENSOR[14];
  int I;
  byte Kp[6];
  byte Kd[6];
  byte Ki[6];
  byte DT[6];
  byte PMax[6];
  byte PMin[6];
};
struct dataRGB {
  unsigned int R;
  unsigned int G;
  unsigned int B;
  unsigned int Y;
};
dataEEPROM eep;
dataRGB eep1;

//TIMER
void run_timer() {
  if (reset_timer == 1) {
    old_time = millis();
    reset_timer = 0;
  }
  timers = (millis() - old_time) / period;
}
void led(byte count,int on,int off) {
  unsigned char Xcount=0;
  setMotor(0,0);
  while(Xcount<count) {
    digitalWrite(buzz,HIGH);digitalWrite(led_timer,HIGH);delay(on);
    digitalWrite(buzz,LOW);digitalWrite(led_timer,LOW);delay(off);
    Xcount++;
  }
}
void tampil_logo_xmegapro(int lama_tampil) {
  lcd.drawBitmap(0, 0, xmega_pro, 128, 64, 1);
  lcd.display();
  delay(lama_tampil);
  lcd.clearDisplay();
}
void setTeamName(char* name) {
  team_name=name;
}
void setMotorType(bool type) {
  motor_type=type;
}
void setSensorSensivity(byte sensivity) {
  sensor_sensivity = sensivity;
}
void setLineFailure(bool on,int err) {
  if(on==0){kondisi_error=0;}
  else{kondisi_error=1;Error=err;}
}
void setMaxTurnSpeed(byte Speed) {
  max_turn_speed=Speed;
}
void setDiameterRoda(float diameter) {
  diameter_roda=diameter;
}
void setThrottleMotor(byte FirstSpeed,byte SpeedThrottle,byte TimeThrottle) {
  first_Speed=FirstSpeed;         //setting Speed awal          4
  speed_Throttle=SpeedThrottle;   //setting speed kelipatannya  3
  time_Throttle=TimeThrottle;     //setting timer kelipatannya  1
}
void setSpeedRem(byte Speed) {
  SpeedRem=Speed;
}
void setKalibrasiBelok(float Speed_kiri,float Speed_kanan) {
  belok_kiri=Speed_kiri;
  belok_kanan=Speed_kanan;
}
void setKalibrasiBelok2(float Speed_kiri,float Speed_kanan) {
  belok2_kiri=Speed_kiri;
  belok2_kanan=Speed_kanan;
}
void ffspeed(unsigned char motorkiri,unsigned char motorkanan) {
  maju_kiri=motorkiri;
  maju_kanan=motorkanan;
}
void bbspeed(unsigned char motorkiri,unsigned char motorkanan) {
  mundur_kiri=motorkiri;
  mundur_kanan=motorkanan;
}
void setRangeColor(int Range_Color) {
  range_color=Range_Color;
}
void setMode(byte opsi) {
  if(opsi==0){mode=opsi;}//Mazesolving
  else if(opsi==1){transporter_init();}//Transporter
  else if(opsi==2){mode=opsi;}//Fire Fighting
}
void setMotorFan(byte FF) {
  if (FF == 0) {
    digitalWrite(PIN_PWM_FAN, HIGH);
    digitalWrite(PIN_MOTOR_FAN, HIGH);
  }
  else {
    analogWrite(PIN_PWM_FAN, 255 - FF);
    digitalWrite(PIN_MOTOR_FAN, HIGH);
  }
}
void setMotor(int LL, int RR) {
  if(LL<180 || RR<180) {spd_ki=spd_ki;spd_ka=spd_ka;}
  else {spd_ki=spd_ki*2.7;spd_ka=spd_ka*2.7;}
  if(flag_start==0 || flag_start==2) {
    if(NUM_PID==0) {
      if(spd_ki<180 || spd_ka<180) {
        eep.Kp[0]=15;
        eep.Kd[0]=10;
        eep.DT[0]=1;
      }
      else {
        eep.Kp[0]=15;
        eep.Kd[0]=10;
        eep.DT[0]=2;
      }
    }

    if (LL == 0) {
      digitalWrite(PIN_PWM_L, HIGH);
      digitalWrite(PIN_MOTOR_L, HIGH);
    }
    else if(LL > 0) {
      if(spd_ki<LL) {
        if((millis() - lastmillis) > time_Throttle*counter_Throttle) {
          spd_ki=spd_ki+speed_Throttle;
          counter_Throttle++;
        }
      }
      else{spd_ki=LL;flag_start=1;}
      analogWrite(PIN_PWM_L, 255 - spd_ki);
      digitalWrite(PIN_MOTOR_L, LOW);
    }
    else {
      if(spd_ki>LL) {
        if((millis() - lastmillis) > time_Throttle*counter_Throttle) {
          spd_ki=spd_ki-speed_Throttle;
          counter_Throttle++;
        }
      }
      else{spd_ki=LL;flag_start=1;}
      analogWrite(PIN_PWM_L, 255 + spd_ki);
      digitalWrite(PIN_MOTOR_L, HIGH);
    }
    if (RR == 0) {
      digitalWrite(PIN_PWM_R, HIGH);
      digitalWrite(PIN_MOTOR_R, HIGH);
    }
    else if (RR > 0) {
      if(spd_ka<RR) {
        if((millis() - lastmillis) > time_Throttle*counter_Throttle) {
          spd_ka=spd_ka+speed_Throttle;
          counter_Throttle++;
        }
      }
      else{spd_ka=RR;flag_start=1;}
      analogWrite(PIN_PWM_R, 255 - spd_ka);
      digitalWrite(PIN_MOTOR_R, HIGH);
    }
    else {
      if(spd_ka>RR) {
        if((millis() - lastmillis) > time_Throttle*counter_Throttle) {
          spd_ka=spd_ka-speed_Throttle;
          counter_Throttle++;
        }
      }
      else{spd_ka=RR;flag_start=1;}
      analogWrite(PIN_PWM_R, 255 + spd_ka);
      digitalWrite(PIN_MOTOR_R, LOW);
    }
  }
  else {
    if(NUM_PID==0) {
      if(LL<180 || RR<180) {
        eep.Kp[0]=15;
        eep.Kd[0]=10;
        eep.DT[0]=1;
      }
      else {
        eep.Kp[0]=15;
        eep.Kd[0]=10;
        eep.DT[0]=2;
      }
    }
    if (LL == 0) {
      digitalWrite(PIN_PWM_L, HIGH);
      digitalWrite(PIN_MOTOR_L, HIGH);
    }
    else if (LL > 0) {
      analogWrite(PIN_PWM_L, 255 - LL);
      digitalWrite(PIN_MOTOR_L, LOW);
    }
    else {
      analogWrite(PIN_PWM_L, 255 + LL);
      digitalWrite(PIN_MOTOR_L, HIGH);
    }
    if (RR == 0) {
      digitalWrite(PIN_PWM_R, HIGH);
      digitalWrite(PIN_MOTOR_R, HIGH);
    }
    else if (RR > 0) {
      analogWrite(PIN_PWM_R, 255 - RR);
      digitalWrite(PIN_MOTOR_R, HIGH);
    }
    else {
      analogWrite(PIN_PWM_R, 255 + RR);
      digitalWrite(PIN_MOTOR_R, LOW);
    }
  }
}
void select_input(byte inp) {
  digitalWrite(S0, inp & 0b0001);
  digitalWrite(S1, inp & 0b0010);
  digitalWrite(S2, inp & 0b0100);
  digitalWrite(S3, inp & 0b1000);
}
void select_output(int i,bool ii) {
  if(i==1){digitalWrite(led_s0,ii);}
  else if(i==2){digitalWrite(led_s1,ii);}
  else if(i==3){digitalWrite(led_s2,ii);}
  else if(i==4){digitalWrite(led_s3,ii);}
  else if(i==5){digitalWrite(led_s4,ii);}
  else if(i==6){digitalWrite(led_s5,ii);}
  else if(i==7){digitalWrite(led_s6,ii);}
  else if(i==8){digitalWrite(led_s7,ii);}
  else if(i==9){digitalWrite(led_s8,ii);}
  else if(i==10){digitalWrite(led_s9,ii);}
  else if(i==11){digitalWrite(led_s10,ii);}
  else if(i==12){digitalWrite(led_s11,ii);}
  else if(i==13){digitalWrite(led_s12,ii);}
  else if(i==14){digitalWrite(led_s13,ii);}
}
void init_sensor() {
  digitalWrite(PIN_EN_SENSOR, HIGH);
  select_input(0);
}
void readEncoder() {
  sens[0]=digitalRead(encL);
  sens[1]=digitalRead(encR);
  // sens[2]=digitalRead(enc_rl);
  // sens[3]=digitalRead(enc_rr);
  for(int i=0;i<2;i++) {
    if(sens[i]==HIGH){data_enc[i]=1;}
    else{data_enc[i]=0;}
    
    if(data_enc_new[i]!=data_enc[i]) {
      if(data_enc_new[i]==1){counter_cw[i]++;}
      data_enc_new[i]=data_enc[i];
    }
  }
}
int readSensor() {
  int dataSensorBit = 0b00000000000000;
  init_sensor();
  for(int i = 1; i < 15; i++) {
    select_input(i);
    adcValue[i - 1] = analogRead(OUT);
    if(adcValue[i-1] > eep.LIMIT_VALUE_SENSOR[i-1]) {
      dataSensorBit = dataSensorBit + (0b10000000000000 >> i-1);
      select_output(i,HIGH);
      hasil_sensor[14-i]=1;
    }
    else{select_output(i,LOW);hasil_sensor[14-i]=0;}
    if(Line == PUTIH){hasil_sensor[14-i]=1-hasil_sensor[14-i];}
  }
  int bufBitSensor = 0b11111111111111;
  if(Line == PUTIH){bufBitSensor = 0b11111111111111 - dataSensorBit;}
  else{bufBitSensor = dataSensorBit;}
  return bufBitSensor;
}
void readcolor(byte Speed_Fan,int timer) {
  setMotor(0,0);
  // select_input(8);
  delay(500);
  
  for(int i=0;i<5;i++){readSensor();}//{adcValue[7] = analogRead(OUT);}
  if(adcValue[7]>(eep1.R)-range_color && adcValue[7]<(eep1.R)+range_color){hasil_color=1;}        //Red
  else if(adcValue[7]>(eep1.G)-range_color && adcValue[7]<(eep1.G)+range_color){hasil_color=2;}   //Green
  // else if(adcValue[7]>(eep1.B)-range_color-5 && adcValue[7]<(eep1.B)+range_color){hasil_color=3;} //Blue
  // else if(adcValue[7]>(eep1.Y)-range_color && adcValue[7]<(eep1.Y)+range_color){hasil_color=4;}   //Yellow
  
  if(hasil_color==1) {
    // digitalWrite(buzz,HIGH);
    setMotorFan(Speed_Fan);delay(timer);
    setMotorFan(0);
    // digitalWrite(buzz,LOW);
  }
  else if(hasil_color==2) {
    for(int i=0;i<3;i++) {
      digitalWrite(buzz,HIGH);
      digitalWrite(led_timer,HIGH);delay(timer/4);
      digitalWrite(buzz,LOW);
      digitalWrite(led_timer,LOW);delay(timer/4);
    }
  }
}
void displaySensor() {
  int sens = readSensor();
  for (int i = 0; i < 14; i++) {
    if ((sens >> i) & 0b00000000000001){lcd.fillRoundRect(10 + (8 * i), 51, 5, 13, 2, WHITE);}
    else{
      lcd.fillRoundRect(10 + (8 * i), 51, 5, 13, 2, BLACK);
      lcd.fillRoundRect(10 + (8 * i), 51 + 13 - 1, 5, 1, 2, WHITE);
    }
  }
}
void calibrateSensor() {
  const int numSensor = 14;
  unsigned int minVal[numSensor], maxVal[numSensor];
  flag_start=1;
  lcd.clearDisplay();
  lcd.setCursor(0, 0);
  lcd.print("Calibrate Sensor..");
  lcd.setCursor(0, 10);
  lcd.print("Please Wait");
  lcd.setCursor(0, 20);
  lcd.print("Robot Will Rotate");
  lcd.display();

  for (int i = 1; i < 15; i++){select_output(i,LOW);}
  
  for (int i = 0; i < numSensor; i++) {
    minVal[i] = 1023;
    maxVal[i] = 0;
  }
  delay(500);
  setMotor(70, -70);
  unsigned long LM_CAL = millis();
  while (millis() - LM_CAL < 3000) {
    int buffSens = readSensor();
    for (int i = 0; i < numSensor; i++) {
      if (adcValue[i] > maxVal[i]) {
        maxVal[i] = adcValue[i];
      }
      if (adcValue[i] < minVal[i]) {
        minVal[i] = adcValue[i];
      }
    }
  }
  setMotor(0, 0);flag_start=0;

  for (int i = 0; i < numSensor; i++) {
    eep.LIMIT_VALUE_SENSOR[i] = ((maxVal[i] - minVal[i]) * (float)((100.0 - sensor_sensivity) / 100.0)) + minVal[i];
  }
  lcd.clearDisplay();
  lcd.setCursor(0, 0);
  lcd.print("Saving Calibration...");
  lcd.display();
  writeEEPROM();
  delay(500);
  for (byte i = 0; i < 3; i++) {
    digitalWrite(buzz, HIGH);digitalWrite(led_timer, HIGH);
    delay(100);
    digitalWrite(buzz, LOW);digitalWrite(led_timer, LOW);
    delay(50);
  }
  lcd.clearDisplay();
}
void calibrateColor() {
  unsigned int minVal=1023, maxVal=0;
  // select_input(8);
  while(1) {
    btn_adcL = analogRead(PIN_ADC_BUTTON_L);
    // adcValue[7] = analogRead(OUT);
    readSensor(); 
    
    if(adcValue[7]>maxVal){maxVal=adcValue[7];}
    if(adcValue[7]<minVal){minVal=adcValue[7];}

    lcd.setCursor(0, 0);
    if(set==1){lcd.print("Calibrate Red...");}
    else if(set==2){lcd.print("Calibrate Green...");}
    else if(set==3){lcd.print("Calibrate Blue...");}
    else if(set==4){lcd.print("Calibrate Yellow...");}
    lcd.setCursor(0, 10);
    lcd.print("Robot Will Rotate");

    lcd.setCursor(0,30);
    lcd.print("ADC:");
    lcd.print(adcValue[7]);
    lcd.setCursor(64,30);
    lcd.print("RANGE:");
    if(set==1){lcd.print(eep1.R);eep1.R = ((maxVal - minVal)/2) + minVal;}
    else if(set==2){lcd.print(eep1.G);eep1.G = ((maxVal - minVal)/2) + minVal;}
    else if(set==3){lcd.print(eep1.B);eep1.B = ((maxVal - minVal)/2) + minVal;}
    else if(set==4){lcd.print(eep1.Y);eep1.Y = ((maxVal - minVal)/2) + minVal;}

    lcd.setCursor(0, 40);
    lcd.print("MIN:");
    lcd.print(minVal);
    lcd.setCursor(64,40);
    lcd.print("MAX:");
    lcd.print(maxVal);

    lcd.display();
    lcd.clearDisplay();

    if (btn_adcL > 1000) {
      while(btn_adcL > 1000){btn_adcL = analogRead(PIN_ADC_BUTTON_L);}
      digitalWrite(buzz, HIGH);digitalWrite(led_timer, HIGH);
      delay(100);
      digitalWrite(buzz, LOW);digitalWrite(led_timer, LOW);
      delay(50);
      break;
    }
  }
  lcd.clearDisplay();
  lcd.setCursor(0, 0);
  lcd.print("Saving Calibration...");
  lcd.setCursor(0, 20);
  if(set==1){lcd.print("Range Red : ");lcd.print(eep1.R);}
  else if(set==2){lcd.print("Range Green : ");lcd.print(eep1.G);}
  else if(set==3){lcd.print("Range Blue : ");lcd.print(eep1.B);}
  else if(set==4){lcd.print("Range Yellow : ");lcd.print(eep1.Y);}
  lcd.display();
  writeEEPROM();
  delay(500);
  for (byte i = 0; i < 3; i++) {
    digitalWrite(buzz, HIGH);digitalWrite(led_timer, HIGH);
    delay(100);
    digitalWrite(buzz, LOW);digitalWrite(led_timer, LOW);
    delay(50);
  }
  lcd.clearDisplay();
}
void PID(byte num) {
    NUM_PID=num;
}
void readEEPROM() {
  EEPROM.get(0, eep);
  EEPROM.get(100, eep1);
}
void writeEEPROM() {
  EEPROM.put(0, eep);
  EEPROM.put(100, eep1);
}
void followLine(int Speed) {
  unsigned long current_millis = millis();
  if (current_millis - lastProcess > eep.DT[NUM_PID]) {
    double deltaTime = (current_millis - lastProcess) / 1000.000;
    lastProcess = millis();
    switch (readSensor()) {
      case 0b00000011000000:                    Err = 0;   time_error=0; break;

      case 0b00000110000000:                    Err = -1;   time_error=0; break;
      case 0b00000100000000:                    Err = -2;   time_error=0; break;
      case 0b00001100000000:                    Err = -3;   time_error=0; break;
      case 0b00001000000000:                    Err = -4;   time_error=0; break;
      case 0b00011000000000:                    Err = -5;   time_error=0; break;
      case 0b00010000000000:                    Err = -6;   time_error=0; break;
      case 0b00110000000000: if(flag_sensor==0){Err = -7;}  time_error=0; break;
      case 0b00100000000000: if(flag_sensor==0){Err = -8;}  time_error=0; break;
      case 0b01100000000000: if(flag_sensor==0){Err = -9;}  time_error=0; break;
      case 0b01000000000000: if(flag_sensor==0){Err = -10;} time_error=0; break;
      case 0b11000000000000: if(flag_sensor==0){Err = -12;} time_error=0; break;
      case 0b10000000000000: if(flag_sensor==0){Err = -14;} time_error=0; break;
      

      case 0b00000001100000:                    Err = 1;    time_error=0; break;
      case 0b00000000100000:                    Err = 2;    time_error=0; break;
      case 0b00000000110000:                    Err = 3;    time_error=0; break;
      case 0b00000000010000:                    Err = 4;    time_error=0; break;
      case 0b00000000011000:                    Err = 5;    time_error=0; break;
      case 0b00000000001000:                    Err = 6;    time_error=0; break;
      case 0b00000000001100: if(flag_sensor==0){Err = 7;}   time_error=0; break;
      case 0b00000000000100: if(flag_sensor==0){Err = 8;}   time_error=0; break;
      case 0b00000000000110: if(flag_sensor==0){Err = 9;}   time_error=0; break;
      case 0b00000000000010: if(flag_sensor==0){Err = 10;}  time_error=0; break;
      case 0b00000000000011: if(flag_sensor==0){Err = 12;}  time_error=0; break;
      case 0b00000000000001: if(flag_sensor==0){Err = 14;}  time_error=0; break;

      case 0b00000000000000:                                time_error++; break;
    }
    P = Err * (double)eep.Kp[NUM_PID] * (-eep.I);
    D = ((Err - lastError) * (double)eep.Kd[NUM_PID]) / deltaTime * (-eep.I);

    lastError = Err;
    int moveVal = (int)P + (int)D;
    int moveLeft = Speed - moveVal;
    int moveRight = Speed + moveVal;
    if (moveLeft < -eep.PMin[NUM_PID]) moveLeft = -eep.PMin[NUM_PID];
    if (moveLeft > eep.PMax[NUM_PID]) moveLeft = eep.PMax[NUM_PID];
    if (moveRight < -eep.PMin[NUM_PID]) moveRight = -eep.PMin[NUM_PID];
    if (moveRight > eep.PMax[NUM_PID]) moveRight = eep.PMax[NUM_PID];
    setMotor(moveLeft, moveRight);
    if(kondisi_error==1){if(time_error>Error){setMotor(0,0);digitalWrite(buzz,HIGH);delay(100);digitalWrite(buzz,LOW);delay(100);}}
  }
}
void motor(int Speed_kiri, int Speed_kanan, long timer) {
  if(flag_step==2){next;}
  long lastmsg = millis();
  spd_ki=Speed_kiri/first_Speed;
  spd_ka=Speed_kanan/first_Speed;
  digitalWrite(led_timer, HIGH);
  while (1) {
    setMotor(Speed_kiri, Speed_kanan);
    if ((millis() - lastmsg) > timer) break;
  }
  digitalWrite(led_timer, LOW);
  lastmillis=millis();counter_Throttle=1;
  if(Speed_kiri<0 || Speed_kanan<0){flag_start=2;}
  else{flag_start=1;}
}
void motorcm(int Speed_kiri, int Speed_kanan, int distance) {
  if(flag_step==2){next;}
  keliling_roda=(3.14*diameter_roda)/16;
  int jarak=distance/keliling_roda;
  spd_ki=Speed_kiri/first_Speed;
  spd_ka=Speed_kanan/first_Speed;
  
  if(Speed_kiri>255){Speed_kiri=255;}
  else if(Speed_kiri<-255){Speed_kiri=-255;}
  if(Speed_kanan>255){Speed_kanan=255;}
  else if(Speed_kanan<-255){Speed_kanan=-255;}

  counter_cw[0]=0;counter_cw[1]=0;
  while (1) {
    readEncoder();
    setMotor(Speed_kiri,Speed_kanan);
    if((counter_cw[0] > jarak) || (counter_cw[1] > jarak)) {break;}
  }
  lastmillis=millis();counter_Throttle=1;
  if(Speed_kiri<0 || Speed_kanan<0){flag_start=2;}
  else{flag_start=1;}
}
void motorfan(byte Speed,long timer) {
  setMotor(0,0);
  setMotorFan(Speed);
  delay(timer);
  setMotorFan(0);
}
void belok(int degree) {
  if(flag_step==2){next;}
  int jarak,Speed=150;
  keliling_roda=(3.14*diameter_roda)/16;

  if(degree>360)degree=360;
  else if(degree<-360)degree=-360;

  if(degree>0 && degree<=100){jarak=degree/keliling_roda/belok_kanan;}
  else if(degree>100 && degree<=360){jarak=degree/keliling_roda/(belok_kanan-1.8);}
  else if(degree<0 && degree>=-100){jarak=(degree*-1)/keliling_roda/belok_kiri;}
  else if(degree<100 && degree>=-360){jarak=(degree*-1)/keliling_roda/(belok_kiri-2.0);}
  
  counter_cw[0]=0;counter_cw[1]=0;
  while (1) {
    readEncoder();
    if(degree>0){setMotor(150,-150);flag_stop=1;}
    else{setMotor(-150,150);flag_stop=2;}
    if((counter_cw[0] > jarak) || (counter_cw[1] > jarak)) break;
  }
  lastmillis=millis();counter_Throttle=1;flag_start=2;
}
void belok2(int degree) {
  if(flag_step==2){next;}
  if(degree>360)degree=360;
  else if(degree<-360)degree=-360;
  long lastmsg = millis();
  spd_ki=150/first_Speed;
  spd_ka=150/first_Speed;
  digitalWrite(led_timer, HIGH);
  
  if(degree>0) {
    while (1) {
      setMotor(150, -150);
      if ((millis() - lastmsg) > degree*belok2_kanan){break;}
    }
    flag_stop=1;
  }
  else {
    while (1) {
      setMotor(-150, 150);
      if ((millis() - lastmsg) > degree*(-belok2_kiri)){break;}
    }
    flag_stop=2;
  }

  digitalWrite(led_timer, LOW);
  lastmillis=millis();counter_Throttle=1;flag_start=2;
}
void test_belok() {
  delay(500);
  belok2(90);motor(-150,150,6);motor(0,0,2000);
  belok2(90);motor(-150,150,6);motor(0,0,2000);
  belok2(90);motor(-150,150,6);motor(0,0,2000);
  belok2(90);motor(-150,150,6);motor(0,0,2000);
  belok2(-90);motor(150,-150,6);motor(0,0,2000);
  belok2(-90);motor(150,-150,6);motor(0,0,2000);
  belok2(-90);motor(150,-150,6);motor(0,0,2000);
  belok2(-90);motor(150,-150,6);setMotor(0,0);
}
void test_belok2() {
  delay(500);
  belok(90);motor(-150,150,6);motor(0,0,2000);
  belok(90);motor(-150,150,6);motor(0,0,2000);
  belok(90);motor(-150,150,6);motor(0,0,2000);
  belok(90);motor(-150,150,6);motor(0,0,2000);
  belok(-90);motor(150,-150,6);motor(0,0,2000);
  belok(-90);motor(150,-150,6);motor(0,0,2000);
  belok(-90);motor(150,-150,6);motor(0,0,2000);
  belok(-90);motor(150,-150,6);setMotor(0,0);
}
void sensor(byte pilih_sensor) {
  if(flag_step==2){next;}
  flag_sensor=pilih_sensor;
}
void linecolor(bool color) {
  if(flag_step==2){next;}
  if (color == white){Line = PUTIH;}
  else {Line = HITAM;}
}
void Ssensor(unsigned char ssensor,byte Speed) {
  readSensor();
  if(ssensor==sl1 || ssensor==fl1 || ssensor==ss1 || ssensor==fs1) {
    while(hasil_sensor[0]==1){followLine(Speed);}
    while(hasil_sensor[0]!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fl,HIGH);
    if(ssensor==fl1 || ssensor==fs1){while(hasil_sensor[0]==1){followLine(Speed);}}
  }
  else if(ssensor==sl2 || ssensor==fl2) {
    while((hasil_sensor[2] || hasil_sensor[3])==1){followLine(Speed);}
    while((hasil_sensor[2] && hasil_sensor[3])!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fl,HIGH);
    if(ssensor==fl2){while((hasil_sensor[2] || hasil_sensor[3])==1){followLine(Speed);}}
  }
  else if(ssensor==sl3 || ssensor==fl3) {
    while((hasil_sensor[1] || hasil_sensor[2])==1){followLine(Speed);}
    while((hasil_sensor[1] && hasil_sensor[2])!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fl,HIGH);
    if(ssensor==fl3){while((hasil_sensor[1] || hasil_sensor[2])==1){followLine(Speed);}}
  }
  else if(ssensor==sl4 || ssensor==fl4) {
    while((hasil_sensor[1] || hasil_sensor[2])==1){followLine(Speed);}
    while((hasil_sensor[1] || hasil_sensor[2])!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fl,HIGH);
    if(ssensor==fl4){while((hasil_sensor[1] || hasil_sensor[2])==1){followLine(Speed);}}
  }
  else if(ssensor==slx || ssensor==flx) {
    while((hasil_sensor[0] || hasil_sensor[1] || hasil_sensor[2])==1){followLine(Speed);}
    while((hasil_sensor[0] || hasil_sensor[1] || hasil_sensor[2])!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fl,HIGH);
    if(ssensor==flx){while((hasil_sensor[0] || hasil_sensor[1] || hasil_sensor[2])==1){followLine(Speed);}}
  }

  else if(ssensor==sr1 || ssensor==fr1 || ssensor==ss14 || ssensor==fs14) {
    while(hasil_sensor[13]==1){followLine(Speed);}
    while(hasil_sensor[13]!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fr,HIGH);
    if(ssensor==fr1 || ssensor==fs14){while(hasil_sensor[13]==1){followLine(Speed);}}
  }
  else if(ssensor==sr2 || ssensor==fr2) {
    while((hasil_sensor[10] || hasil_sensor[11])==1){followLine(Speed);}
    while((hasil_sensor[10] && hasil_sensor[11])!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fr,HIGH);
    if(ssensor==fr2){while((hasil_sensor[10] || hasil_sensor[11])==1){followLine(Speed);}}
  }
  else if(ssensor==sr3 || ssensor==fr3) {
    while((hasil_sensor[11] || hasil_sensor[12])==1){followLine(Speed);}
    while((hasil_sensor[11] && hasil_sensor[12])!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fr,HIGH);
    if(ssensor==fr3){while((hasil_sensor[11] || hasil_sensor[12])==1){followLine(Speed);}}
  }
  else if(ssensor==sr4 || ssensor==fr4) {
    while((hasil_sensor[10] || hasil_sensor[11])==1){followLine(Speed);}
    while((hasil_sensor[10] || hasil_sensor[11])!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fr,HIGH);
    if(ssensor==fr4){while((hasil_sensor[10] || hasil_sensor[11])==1){followLine(Speed);}}
  }
  else if(ssensor==srx || ssensor==frx) {
    while((hasil_sensor[11] || hasil_sensor[12] || hasil_sensor[13])==1){followLine(Speed);}
    while((hasil_sensor[11] || hasil_sensor[12] || hasil_sensor[13])!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fr,HIGH);
    if(ssensor==frx){while((hasil_sensor[11] || hasil_sensor[12] || hasil_sensor[13])==1){followLine(Speed);}}
  }

  else if(ssensor==sf1 || ssensor==ff1) {
    while((hasil_sensor[0] || hasil_sensor[13])==1){followLine(Speed);}
    while(((hasil_sensor[0] || hasil_sensor[1]) && (hasil_sensor[12] || hasil_sensor[13]))!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fl,HIGH);digitalWrite(led_fr,HIGH);
    if(ssensor==ff1){while((hasil_sensor[0] || hasil_sensor[13])==1){followLine(Speed);}}
  }
  else if(ssensor==sf2 || ssensor==ff2) {
    while((hasil_sensor[2] || hasil_sensor[11])==1){followLine(Speed);}
    while(((hasil_sensor[2] || hasil_sensor[3]) && (hasil_sensor[10] || hasil_sensor[11]))!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fl,HIGH);digitalWrite(led_fr,HIGH);
    if(ssensor==ff2){while((hasil_sensor[2] || hasil_sensor[11])==1){followLine(Speed);}}
  }
  else if(ssensor==sf3 || ssensor==ff3) {
    while((hasil_sensor[1] || hasil_sensor[12])==1){followLine(Speed);}
    while(((hasil_sensor[1] || hasil_sensor[2]) && (hasil_sensor[11] || hasil_sensor[12]))!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fl,HIGH);digitalWrite(led_fr,HIGH);
    if(ssensor==ff3){while((hasil_sensor[1] || hasil_sensor[12])==1){followLine(Speed);}}
  }
  else if(ssensor==sfx || ssensor==ffx) {
    while((hasil_sensor[0] || hasil_sensor[13])==1){followLine(Speed);}
    while(((hasil_sensor[0] || hasil_sensor[1] || hasil_sensor[2]) && (hasil_sensor[11] || hasil_sensor[12] || hasil_sensor[13]))!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fl,HIGH);digitalWrite(led_fr,HIGH);
    if(ssensor==ffx){while((hasil_sensor[0] || hasil_sensor[13])==1){followLine(Speed);}}
  }

  else if(ssensor==ss2 || ssensor==fs2) {
    while(hasil_sensor[1]==1){followLine(Speed);}
    while(hasil_sensor[1]!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fl,HIGH);
    if(ssensor==fs2){while(hasil_sensor[1]==1){followLine(Speed);}}
  }
  else if(ssensor==ss3 || ssensor==fs3) {
    while(hasil_sensor[2]==1){followLine(Speed);}
    while(hasil_sensor[2]!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fl,HIGH);
    if(ssensor==fs3){while(hasil_sensor[2]==1){followLine(Speed);}}
  }
  else if(ssensor==ss4 || ssensor==fs4) {
    while(hasil_sensor[3]==1){followLine(Speed);}
    while(hasil_sensor[3]!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fl,HIGH);
    if(ssensor==fs4){while(hasil_sensor[3]==1){followLine(Speed);}}
  }
  else if(ssensor==ss5 || ssensor==fs5) {
    while(hasil_sensor[4]==1){followLine(Speed);}
    while(hasil_sensor[4]!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fl,HIGH);
    if(ssensor==fs5){while(hasil_sensor[4]==1){followLine(Speed);}}
  }
  else if(ssensor==ss6 || ssensor==fs6) {
    while(hasil_sensor[5]==1){followLine(Speed);}
    while(hasil_sensor[5]!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fl,HIGH);
    if(ssensor==fs6){while(hasil_sensor[5]==1){followLine(Speed);}}
  }
  else if(ssensor==ss7 || ssensor==fs7) {
    while(hasil_sensor[6]==1){followLine(Speed);}
    while(hasil_sensor[6]!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fl,HIGH);
    if(ssensor==fs7){while(hasil_sensor[6]==1){followLine(Speed);}}
  }
  else if(ssensor==ss8 || ssensor==fs8) {
    while(hasil_sensor[7]==1){followLine(Speed);}
    while(hasil_sensor[7]!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fr,HIGH);
    if(ssensor==fs8){while(hasil_sensor[7]==1){followLine(Speed);}}
  }
  else if(ssensor==ss9 || ssensor==fs9) {
    while(hasil_sensor[8]==1){followLine(Speed);}
    while(hasil_sensor[8]!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fr,HIGH);
    if(ssensor==fs9){while(hasil_sensor[8]==1){followLine(Speed);}}
  }
  else if(ssensor==ss10 || ssensor==fs10) {
    while(hasil_sensor[9]==1){followLine(Speed);}
    while(hasil_sensor[9]!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fr,HIGH);
    if(ssensor==fs7){while(hasil_sensor[9]==1){followLine(Speed);}}
  }
  else if(ssensor==ss11 || ssensor==fs11) {
    while(hasil_sensor[10]==1){followLine(Speed);}
    while(hasil_sensor[10]!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fr,HIGH);
    if(ssensor==fs11){while(hasil_sensor[10]==1){followLine(Speed);}}
  }
  else if(ssensor==ss12 || ssensor==fs12) {
    while(hasil_sensor[11]==1){followLine(Speed);}
    while(hasil_sensor[11]!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fr,HIGH);
    if(ssensor==fs12){while(hasil_sensor[11]==1){followLine(Speed);}}
  }
  else if(ssensor==ss13 || ssensor==fs13) {
    while(hasil_sensor[12]==1){followLine(Speed);}
    while(hasil_sensor[12]!=1){followLine(Speed);}digitalWrite(buzz,HIGH);digitalWrite(led_fr,HIGH);
    if(ssensor==fs13){while(hasil_sensor[12]==1){followLine(Speed);}}
  }
}
void linedelay(byte Speed, long timer, int remm) {
  if(flag_step==2){next;}
  long lastmsg = millis();
  spd_ki=Speed/first_Speed;
  spd_ka=Speed/first_Speed;
  digitalWrite(led_timer, HIGH);
  while (1) {
    followLine(Speed);
    if ((millis() - lastmsg) > timer) break;
  }
  digitalWrite(led_timer, LOW);
  if(remm>0){flag_start=1;setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0){flag_start=1;setMotor(SpeedRem,SpeedRem);delay(remm*-1);}

  lastmillis=millis();counter_Throttle=1;flag_start=1;
}
void linecm(byte Speed,int distance,int remm) {
  if(flag_step==2){next;}
  bool data_enc_new[2];
  spd_ki=Speed/first_Speed;
  spd_ka=Speed/first_Speed;
  keliling_roda=(3.14*diameter_roda)/16;
  int jarak=distance/keliling_roda;
  counter_cw[0]=0;counter_cw[1]=0;
  while (1) {
    readEncoder();
    followLine(Speed);
    if((counter_cw[0] > jarak) || (counter_cw[1] > jarak)){break;}
  }
  if(remm>0){flag_start=1;setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0){flag_start=1;setMotor(SpeedRem,SpeedRem);delay(remm*-1);}

  lastmillis=millis();counter_Throttle=1;flag_start=1;
}
void linecm2(byte Speed,int distance,int remm) {
  if(flag_step==2){next;}
  float jarak;
  long timer_akhir=0;
  spd_ki=Speed/first_Speed;
  spd_ka=Speed/first_Speed;
  if(flag_start==0) {
    if(Speed>=0 && Speed<=50){timer_akhir=map(Speed,0,50,54200,18800);}          //50
    else if(Speed>=51 && Speed<=100){timer_akhir=map(Speed,51,100,18800,9700);}  //100
    else if(Speed>=101 && Speed<=150){timer_akhir=map(Speed,101,150,9700,6700);} //150
    else if(Speed>=151 && Speed<=200){timer_akhir=map(Speed,151,200,6700,5500);} //200
    else if(Speed>=201 && Speed<=255){timer_akhir=map(Speed,201,255,5500,5000);} //255
    jarak=map(distance,0,1000,0,timer_akhir);
  }
  else if(flag_start==1) {
    if(Speed>=0 && Speed<=50){timer_akhir=map(Speed,0,50,47000,17700);}          //50
    else if(Speed>=51 && Speed<=100){timer_akhir=map(Speed,51,100,17700,8000);}  //100
    else if(Speed>=101 && Speed<=150){timer_akhir=map(Speed,101,150,8000,5100);} //150
    else if(Speed>=151 && Speed<=200){timer_akhir=map(Speed,151,200,5100,3000);} //200
    else if(Speed>=201 && Speed<=255){timer_akhir=map(Speed,201,255,3000,2700);} //255
    jarak=map(distance,0,1000,0,timer_akhir);
  }
  else {
    if(Speed>=0 && Speed<=50){timer_akhir=map(Speed,0,50,55000,20500);}          //50
    else if(Speed>=51 && Speed<=100){timer_akhir=map(Speed,51,100,20500,10500);} //100
    else if(Speed>=101 && Speed<=150){timer_akhir=map(Speed,101,150,10500,7100);}//150
    else if(Speed>=151 && Speed<=200){timer_akhir=map(Speed,151,200,7100,5800);} //200
    else if(Speed>=201 && Speed<=255){timer_akhir=map(Speed,201,255,5800,5500);} //255
    jarak=map(distance,0,1000,0,timer_akhir);
  }
  long lastmsg = millis();
  while (1) {
    followLine(Speed);
    if((millis() - lastmsg) > jarak) break;
  }
  if(remm>0){flag_start=1;setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0){flag_start=1;setMotor(SpeedRem,SpeedRem);delay(remm*-1);}

  lastmillis=millis();counter_Throttle=1;flag_start=1;
}
void lostline(byte Speed,int remm) {
  if(flag_step==2){next;}
  int datasensor;
  spd_ki=Speed/first_Speed;
  spd_ka=Speed/first_Speed;

  datasensor=readSensor();
  while(datasensor != 0b00000000){datasensor=readSensor();followLine(Speed);}

  if(remm>0){flag_start=1;setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0){flag_start=1;setMotor(SpeedRem,SpeedRem);delay(remm*-1);}

  lastmillis=millis();counter_Throttle=1;flag_start=1;
}
void lostline2(byte Speed,int remm,int missing) {
  if(flag_step==2){next;}
  int datasensor;
  spd_ki=Speed/first_Speed;
  spd_ka=Speed/first_Speed;
  
  datasensor=readSensor();
  while(datasensor != 0b00000000){datasensor=readSensor();followLine(Speed);}
  setMotor(Speed,Speed);delay(missing);

  if(remm>0){flag_start=1;setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0){flag_start=1;setMotor(SpeedRem,SpeedRem);delay(remm*-1);}

  lastmillis=millis();counter_Throttle=1;flag_start=1;
}
void findline(int Speed_kiri,int Speed_kanan,int remm) {
  if(flag_step==2){next;}
  if(Speed_kiri>255){Speed_kiri=255;}
  else if(Speed_kiri<-255){Speed_kiri=-255;}
  if(Speed_kanan>255){Speed_kanan=255;}
  else if(Speed_kanan<-255){Speed_kanan=-255;}
  spd_ki=Speed_kiri/first_Speed;
  spd_ka=Speed_kanan/first_Speed;
  
  while(hasil_sensor[0]!=1 || hasil_sensor[1]!=1 || hasil_sensor[2]!=1 || hasil_sensor[3]!=1 || hasil_sensor[4]!=1 || hasil_sensor[5]!=1 || hasil_sensor[6]!=1 || hasil_sensor[7]!=1)
  {readSensor();setMotor(Speed_kiri,Speed_kanan);}
    
  if(remm>0){flag_start=1;setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0){flag_start=1;setMotor(SpeedRem,SpeedRem);delay(remm*-1);}
  
  lastmillis=millis();counter_Throttle=1;flag_start=1;
}
void line(unsigned char ssensor,byte Speed,int remm) {
  if(flag_step==2){next;}
  spd_ki=Speed/first_Speed;
  spd_ka=Speed/first_Speed;
  Ssensor(ssensor,Speed);
  digitalWrite(buzz,LOW);
  digitalWrite(led_fl,LOW);
  digitalWrite(led_fr,LOW);

  if(remm>0){flag_start=1;setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0){flag_start=1;setMotor(SpeedRem,SpeedRem);delay(remm*-1);}

  lastmillis=millis();counter_Throttle=1;flag_start=1;
}
void linecount(byte count,unsigned char ssensor,byte Speed,int remm) {
  if(flag_step==2){next;}
  byte Xcount=0;
  spd_ki=Speed/first_Speed;
  spd_ka=Speed/first_Speed;
  while(Xcount<count) {
    Ssensor(ssensor,Speed);
    digitalWrite(buzz,LOW);
    Xcount++;
  }
  digitalWrite(buzz,LOW);
  
  if(remm>0){flag_start=1;setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0){flag_start=1;setMotor(SpeedRem,SpeedRem);delay(remm*-1);}

  lastmillis=millis();counter_Throttle=1;flag_start=1;
}
void linesoft(unsigned char ssensor,byte Speedfast,int remm,int distance) {
  if(flag_step==2){next;}
  int jarak;
  if(distance>50){jarak=distance-10;}
  else{jarak=distance-(map(distance,2,50,2,10));}
  linecm(Speedfast,jarak,0);
  Ssensor(ssensor,Speedfast/2);
  digitalWrite(buzz,LOW);

  if(remm>0){flag_start=1;setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0){flag_start=1;setMotor(SpeedRem,SpeedRem);delay(remm*-1);}

  lastmillis=millis();counter_Throttle=1;flag_start=1;
}
void linesoft2(unsigned char ssensor,byte Speedfast,int remm,int distance,byte Speedslow) {
  if(flag_step==2){next;}
  int jarak;
  if(distance>40){jarak=distance-10;}
  else{jarak=distance-(map(distance,2,50,2,10));}
  linecm(Speedfast,jarak,0);
  Ssensor(ssensor,Speedslow);
  digitalWrite(buzz,LOW);

  if(remm>0){flag_start=1;setMotor(-SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0){flag_start=1;setMotor(SpeedRem,SpeedRem);delay(remm*-1);}
  
  lastmillis=millis();counter_Throttle=1;flag_start=1;
}
void left_normal(byte Speed_kiri,byte Speed_kanan,int remm) {
  if(flag_step==2){next;}
  if(Speed_kiri>max_turn_speed){Speed_kiri=max_turn_speed;}
  if(Speed_kanan>max_turn_speed){Speed_kanan=max_turn_speed;}
  byte flag_err=0;
  flag_start=1;
  readSensor();
  while(hasil_sensor[0]==1){readSensor();setMotor(-Speed_kiri,Speed_kanan);} //0 == baground
  readSensor();
  while(1) {
    readSensor();
    if(flag_err==0) {
      setMotor(-Speed_kiri,Speed_kanan);
      if((hasil_sensor[0] && hasil_sensor[sensbelok])==1){flag_err=1;}  //0 dan sensbelok == line
      else if(hasil_sensor[0]==1){setMotor(-Speed_kiri,Speed_kanan);break;} //0 == line
    }
    else if(flag_err==1) {
      setMotor(-Speed_kiri/5,Speed_kanan/5);
      if((hasil_sensor[0] || hasil_sensor[sensbelok])!=1){flag_err=2;}  //0 dan sensbelok == baground
      else if(hasil_sensor[0]==1 && hasil_sensor[sensbelok]!=1){setMotor(-Speed_kiri,Speed_kanan);break;}//0 == line dan sensbelok == baground
    }
    else if(flag_err==2) {
      if(hasil_sensor[0]==1){setMotor(-Speed_kiri,Speed_kanan);break;}  //0 == line
      else if(hasil_sensor[sensbelok]==1){break;} //sensbelok == line
    }
  }
  while(hasil_sensor[sensbelok]!=1){readSensor();}
  
  if(remm>0){setMotor(SpeedRem,-SpeedRem);delay(remm);}
  else if(remm<0){setMotor(-SpeedRem,SpeedRem);delay(remm*-1);}

  lastmillis=millis();counter_Throttle=1;flag_start=2;flag_stop=2;
}
void right_normal(byte Speed_kiri,byte Speed_kanan,int remm) {
  if(flag_step==2){next;}
  if(Speed_kiri>max_turn_speed){Speed_kiri=max_turn_speed;}
  if(Speed_kanan>max_turn_speed){Speed_kanan=max_turn_speed;}
  byte flag_err=0;
  flag_start=1;
  readSensor();
  while(hasil_sensor[13]==1){readSensor();setMotor(Speed_kiri,-Speed_kanan);} //0 == baground
  readSensor();
  while(1) {
    readSensor();
    if(flag_err==0) {
      setMotor(Speed_kiri,-Speed_kanan);
      if((hasil_sensor[13] && hasil_sensor[sensbelok])==1){flag_err=1;}  //0 dan sensbelok == line
      else if(hasil_sensor[13]==1){setMotor(Speed_kiri,-Speed_kanan);break;} //0 == line
    }
    else if(flag_err==1) {
      setMotor(Speed_kiri/8,-Speed_kanan/8);
      if((hasil_sensor[13] || hasil_sensor[sensbelok])!=1){flag_err=2;}  //0 dan sensbelok == baground
      else if(hasil_sensor[13]==1 && hasil_sensor[sensbelok]!=1){setMotor(Speed_kiri,-Speed_kanan);break;}//0 == line dan sensbelok == baground
    }
    else if(flag_err==2) {
      if(hasil_sensor[13]==1){setMotor(Speed_kiri,-Speed_kanan);break;}  //0 == line
      else if(hasil_sensor[sensbelok]==1){break;} //sensbelok == line
    }
  }
  while(hasil_sensor[sensbelok]!=1){readSensor();}
  
  if(remm>0){setMotor(-SpeedRem,SpeedRem);delay(remm);}
  else if(remm<0){setMotor(SpeedRem,-SpeedRem);delay(remm*-1);}

  lastmillis=millis();counter_Throttle=1;flag_start=2;flag_stop=1;
}
void left(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=2;
  left_normal(Speed_kiri,Speed_kanan,remm);
}
void right(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=11;
  right_normal(Speed_kiri,Speed_kanan,remm);
}
void left1(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=0;
  left_normal(Speed_kiri,Speed_kanan,remm);
}
void left2(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=1;
  left_normal(Speed_kiri,Speed_kanan,remm);
}
void left3(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=2;
  left_normal(Speed_kiri,Speed_kanan,remm);
}
void left4(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=3;
  left_normal(Speed_kiri,Speed_kanan,remm);
}
void left5(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=4;
  left_normal(Speed_kiri,Speed_kanan,remm);
}
void left6(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=5;
  left_normal(Speed_kiri,Speed_kanan,remm);
}
void left7(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=6;
  left_normal(Speed_kiri,Speed_kanan,remm);
}
void left8(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=7;
  left_normal(Speed_kiri,Speed_kanan,remm);
}
void left9(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=8;
  left_normal(Speed_kiri,Speed_kanan,remm);
}
void left10(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=9;
  left_normal(Speed_kiri,Speed_kanan,remm);
}
void left11(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=10;
  left_normal(Speed_kiri,Speed_kanan,remm);
}
void left12(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=11;
  left_normal(Speed_kiri,Speed_kanan,remm);
}
void left13(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=12;
  left_normal(Speed_kiri,Speed_kanan,remm);
}
void left14(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=13;
  left_normal(Speed_kiri,Speed_kanan,remm);
}
void right1(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=0;
  right_normal(Speed_kiri,Speed_kanan,remm);
}
void right2(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=1;
  right_normal(Speed_kiri,Speed_kanan,remm);
}
void right3(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=2;
  right_normal(Speed_kiri,Speed_kanan,remm);
}
void right4(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=3;
  right_normal(Speed_kiri,Speed_kanan,remm);
}
void right5(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=4;
  right_normal(Speed_kiri,Speed_kanan,remm);
}
void right6(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=5;
  right_normal(Speed_kiri,Speed_kanan,remm);
}
void right7(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=6;
  right_normal(Speed_kiri,Speed_kanan,remm);
}
void right8(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=7;
  right_normal(Speed_kiri,Speed_kanan,remm);
}
void right9(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=8;
  right_normal(Speed_kiri,Speed_kanan,remm);
}
void right10(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=9;
  right_normal(Speed_kiri,Speed_kanan,remm);
}
void right11(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=10;
  right_normal(Speed_kiri,Speed_kanan,remm);
}
void right12(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=11;
  right_normal(Speed_kiri,Speed_kanan,remm);
}
void right13(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=12;
  right_normal(Speed_kiri,Speed_kanan,remm);
}
void right14(byte Speed_kiri,byte Speed_kanan,int remm) {
  sensbelok=13;
  right_normal(Speed_kiri,Speed_kanan,remm);
}
void centerline() {
  int datasensor,waktu=0;
  while(1) {
    datasensor=readSensor();
    if(hasil_sensor[6]==1 && hasil_sensor[7]==1){break;}
    else if(hasil_sensor[6]==1){setMotor(-25,25);waktu=0;}
    else if(hasil_sensor[7]==1){setMotor(25,-25);waktu=0;}

    else if(hasil_sensor[5]==1){setMotor(-50,50);waktu=0;}
    else if(hasil_sensor[8]==1){setMotor(50,-50);waktu=0;}

    else if(hasil_sensor[4]==1){setMotor(-100,100);waktu=0;}
    else if(hasil_sensor[9]==1){setMotor(100,-100);waktu=0;}

    else if(hasil_sensor[3]==1){setMotor(-150,150);waktu=0;}
    else if(hasil_sensor[10]==1){setMotor(150,-150);waktu=0;}

    else if(hasil_sensor[2]==1){setMotor(-200,200);waktu=0;}
    else if(hasil_sensor[11]==1){setMotor(200,-200);waktu=0;}

    else if(hasil_sensor[1]==1){setMotor(-200,200);waktu=0;}
    else if(hasil_sensor[12]==1){setMotor(200,-200);waktu=0;}

    else if(hasil_sensor[0]==1){setMotor(-200,200);waktu=0;}
    else if(hasil_sensor[13]==1){setMotor(200,-200);waktu=0;}
    else if(datasensor == 0b00000000){waktu++;}
    if(waktu>100){break;}
  }
}

/////////////////////////////////////////////////////////// TRANSPORTER ////////////////////////////////////////////////////////////
void ambil(byte Speed) {
  int datasensor;
  setMotor(0,0);
  transporter_lengan(1,20);
  datasensor=readSensor();
  while((hasil_sensor[3] || hasil_sensor[10])==1){datasensor=readSensor();followLine(Speed);}
  while(((hasil_sensor[3] || hasil_sensor[10])!=1) && (datasensor != 0b00000000)){datasensor=readSensor();followLine(Speed);}
  setMotor(30,30);
  transporter_capit(1,20);
  delay(50);
  transporter_lengan(0,20);
  delay(150);
}
void ambiltime(byte Speed, long timer, int remm) {
  setMotor(0,0);
  transporter_lengan(1,20);
  linedelay(Speed,timer,remm);
  setMotor(0,0);
  transporter_capit(1,20);
  delay(200);
  transporter_lengan(0,20);
  delay(50);
}
void ambiltime2(int Speed_kiri, int Speed_kanan, long timer) {
  setMotor(0,0);
  transporter_lengan(1,20);
  motor(Speed_kiri,Speed_kanan,timer);
  setMotor(0,0);
  transporter_capit(1,20);
  delay(200);
  transporter_lengan(0,20);
  delay(50);
}
void ambilcm(byte Speed, int distance, int remm) {
  setMotor(0,0);
  transporter_lengan(1,20);
  linecm(Speed,distance,remm);
  setMotor(0,0);
  transporter_capit(1,20);
  delay(200);
  transporter_lengan(0,20);
  delay(50);
}
void ambilcm2(byte Speed, int distance, int remm) {
  setMotor(0,0);
  transporter_lengan(1,20);
  linecm2(Speed,distance,remm);
  setMotor(0,0);
  transporter_capit(1,20);
  delay(200);
  transporter_lengan(0,20);
  delay(50);
}
void tumpuk() {
  setMotor(0,0);
  transporter_lengan(1,20);
  delay(200);
  transporter_capit(0,20);
  delay(100);
  transporter_lengan(0,20);
  delay(50);
  motor(-100,-100,50);
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void cwL() {
  if(digitalRead(encL)==HIGH){digitalWrite(led_encL,HIGH);}
  else{digitalWrite(led_encL,LOW);}
}
void cwR() {
  if(digitalRead(encR)==HIGH){digitalWrite(led_encR,HIGH);}
  else{digitalWrite(led_encR,LOW);}
}
void rem(int timer) {
  setMotor(0,0);
  delay(timer);
}
void step() {
  if(flag_step==0 || flag_step==2) {
    setMotorFan(0);
    flag_start=1;
    digitalWrite(buzz,LOW);
    if(flag_stop==1){setMotor(-150,150);delay(6);}
    else if(flag_stop==2){setMotor(150,-150);delay(6);}
    flag_stop=0;
    setMotor(0,0);
    while (1) {
      btn_adcR = analogRead(PIN_ADC_BUTTON_R);
      displaySensor();
      lcd.drawRoundRect(50, 0, 78, 13, 3, WHITE);
      lcd.setCursor(89, 0 + 3);
      lcd.print("CANCEL");
      lcd.fillTriangle(
        85, 51 + 3,
        85, 51 + 3 + 6,
        85 - 3, 51 + 3 + 3, WHITE);
      lcd.setCursor(62, 0 + 3);
      lcd.print("Run");

      if (btn_adcR > 450) {
        while (btn_adcR > 450) {
          btn_adcR = analogRead(PIN_ADC_BUTTON_R);
          lcd.setCursor(22, 10);
          lcd.print("Ready Position");
          lcd.setCursor(22, 35);
          lcd.print("Release button");
          lcd.setCursor(28, 45);
          lcd.print("to RUN Robot");
          digitalWrite(led_timer, HIGH);

          lcd.display();
          lcd.clearDisplay();
        }
        lcd.clearDisplay();
        lcd.drawBitmap(0, 0, xmega_pro, 128, 64, 1);
        lcd.display();
        digitalWrite(led_timer,LOW);digitalWrite(led_fl,LOW);digitalWrite(led_fr,LOW);
        break;
      }
      lcd.display();
      lcd.clearDisplay();
    }
    lastmillis=millis();counter_Throttle=1;flag_start=0;
  }
}
void setup() {
  // Serial.begin(115200);
  pinMode(PIN_PWM_L, OUTPUT);
  pinMode(PIN_MOTOR_L, OUTPUT);
  pinMode(PIN_PWM_R, OUTPUT);
  pinMode(PIN_MOTOR_R, OUTPUT);
  pinMode(PIN_PWM_FAN, OUTPUT);
  pinMode(PIN_MOTOR_FAN, OUTPUT);
  pinMode(led_timer, OUTPUT);
  pinMode(led_fl, OUTPUT);
  pinMode(led_fr, OUTPUT);
  pinMode(led_s0, OUTPUT);
  pinMode(led_s1, OUTPUT);
  pinMode(led_s2, OUTPUT);
  pinMode(led_s3, OUTPUT);
  pinMode(led_s4, OUTPUT);
  pinMode(led_s5, OUTPUT);
  pinMode(led_s6, OUTPUT);
  pinMode(led_s7, OUTPUT);
  pinMode(led_s8, OUTPUT);
  pinMode(led_s9, OUTPUT);
  pinMode(led_s10, OUTPUT);
  pinMode(led_s11, OUTPUT);
  pinMode(led_s12, OUTPUT);
  pinMode(led_s13, OUTPUT);
  pinMode(buzz,OUTPUT);
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(PIN_EN_SENSOR, OUTPUT);
  pinMode(OUT, INPUT);
  pinMode(PIN_ADC_BUTTON_L, INPUT);
  pinMode(PIN_ADC_BUTTON_R, INPUT);
  pinMode(led_encL, OUTPUT);
  pinMode(led_encR, OUTPUT);
  pinMode(encL, INPUT);
  pinMode(encR, INPUT);

  digitalWrite(PIN_EN_SENSOR, LOW);
  digitalWrite(S0, HIGH);
  digitalWrite(S1, HIGH);
  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  attachInterrupt(digitalPinToInterrupt(encL), cwL, CHANGE);
  attachInterrupt(digitalPinToInterrupt(encR), cwR, CHANGE);
  setMotor(0,0);
  setMotorFan(0);

  readEEPROM();
  #include "setting.h"

  //////////////////////////////////// LCD SH1106G ////////////////////////////////////
  // lcd.begin(i2c_Address, true);  // Address 0x3C default
  //////////////////////////////////// LCD SSD1306 ////////////////////////////////////
  lcd.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  
  lcd.clearDisplay();
  lcd.setRotation(2);
  lcd.setTextColor(WHITE);
  tampil_logo_xmegapro(250);
  lcd.clearDisplay();

  digitalWrite(PIN_EN_SENSOR, HIGH);
  delay(40);
  for (int i = 0; i < 7; i++) {
    select_output(i,HIGH);
    select_output(13-i,HIGH);
    if(i==0){tone(buzz,800);digitalWrite(led_timer, HIGH);}
    if(i==3){tone(buzz,1300);digitalWrite(led_timer, HIGH);}
    if(i==6){tone(buzz,1800);digitalWrite(led_timer, HIGH);}
    else{digitalWrite(led_timer, LOW);}
    delay(40);
  }
  for (int i = 0; i < 7; i++) {
    select_output(6-i,LOW);
    select_output(7+i,LOW);
    if(i==1){tone(buzz,2300);digitalWrite(led_timer, HIGH);}
    if(i==3){tone(buzz,2500);digitalWrite(led_timer, HIGH);}
    if(i==5){tone(buzz,3000);digitalWrite(led_timer, HIGH);}
    else{digitalWrite(led_timer, LOW);}
    delay(40);
  }
  noTone(buzz);digitalWrite(led_timer, LOW);
  init_sensor();
}
void loop() {
  while (1) {
    volt_baterai = analogRead(A3) / 68.2;
    volt_stepup = analogRead(A4) / 68.2;
    btn_adcL = analogRead(PIN_ADC_BUTTON_L);
    btn_adcR = analogRead(PIN_ADC_BUTTON_R);
    lcd.drawRoundRect(0, 0, 128, 11, 2, WHITE);
    displaySensor();

    if(menu==0) {
      lcd.setCursor(2, 2);
      lcd.print(volt_baterai, 2);
      lcd.setCursor(30, 2);
      lcd.print(team_name);
      lcd.setCursor(97, 2);
      lcd.print(volt_stepup, 2);

      lcd.drawRoundRect(11, 13, 21, 11, 2, WHITE);
      lcd.setCursor(13, 15);
      lcd.print("MOD");
      lcd.drawRoundRect(0, 25, 21, 11, 2, WHITE);
      lcd.setCursor(2, 27);
      lcd.print("CAL");
      lcd.drawRoundRect(11, 37, 21, 11, 2, WHITE);
      lcd.setCursor(13, 39);
      lcd.print("PID");

      lcd.drawRoundRect(96, 13, 21, 11, 2, WHITE);
      lcd.setCursor(105, 15);
      lcd.print("1");
      lcd.drawRoundRect(107, 25, 21, 11, 2, WHITE);
      lcd.setCursor(116, 27);
      lcd.print("2");
      lcd.drawRoundRect(96, 37, 21, 11, 2, WHITE);
      lcd.setCursor(105, 39);
      lcd.print("3");
      lcd.drawBitmap(35, 14, xmega_pro2, 58, 35, 1);

      if(flag_step==0) {                          //mode step normal
        if (btn_adcL > 650 && btn_adcL < 750) {
          while(btn_adcL > 650 && btn_adcL < 750){btn_adcL = analogRead(PIN_ADC_BUTTON_L);}
          flag_step=1;
          for(int i=0;i<3;i++) {
            digitalWrite(buzz,HIGH);
            digitalWrite(led_timer,HIGH);
            delay(100);
            digitalWrite(buzz,LOW);
            digitalWrite(led_timer,LOW);
            delay(50);
          }
        }
      }
      else if(flag_step==1) {                     //mode step skip
        if (btn_adcL > 650 && btn_adcL < 750) {
          while(btn_adcL > 650 && btn_adcL < 750){btn_adcL = analogRead(PIN_ADC_BUTTON_L);}
          flag_step=2;
          for(int i=0;i<5;i++) {
            digitalWrite(buzz,HIGH);
            digitalWrite(led_timer,HIGH);
            delay(100);
            digitalWrite(buzz,LOW);
            digitalWrite(led_timer,LOW);
            delay(50);
          }
        }
      }
      else {                                      //mode step all
        if (btn_adcL > 650 && btn_adcL < 750) {
          while(btn_adcL > 650 && btn_adcL < 750){btn_adcL = analogRead(PIN_ADC_BUTTON_L);}
          flag_step=0;
          for(int i=0;i<1;i++) {
            digitalWrite(buzz,HIGH);
            digitalWrite(led_timer,HIGH);
            delay(100);
            digitalWrite(buzz,LOW);
            digitalWrite(led_timer,LOW);
            delay(50);
          }
        }
      }
      if (btn_adcL > 1000) {                      //Calibrasi
        while(btn_adcL > 1000){btn_adcL = analogRead(PIN_ADC_BUTTON_L);}
        digitalWrite(buzz,HIGH);
        digitalWrite(led_timer,HIGH);
        delay(100);
        digitalWrite(buzz,LOW);
        digitalWrite(led_timer,LOW);
        delay(50);
        if(mode==2){menu=1;}
        else{calibrateSensor();}
      }
      else if (btn_adcL > 450 && btn_adcL < 550) {     //PID
        while(btn_adcL > 450 && btn_adcL < 550){btn_adcL = analogRead(PIN_ADC_BUTTON_L);}
        digitalWrite(buzz,HIGH);
        digitalWrite(led_timer,HIGH);
        delay(100);
        digitalWrite(buzz,LOW);
        digitalWrite(led_timer,LOW);
        delay(50);
        menu=2;
        NUM_PID=1;
      }

      if(btn_adcR > 650 && btn_adcR < 750) {      //Lintasan 1
        while(btn_adcR > 650 && btn_adcR < 750) {
          btn_adcR = analogRead(PIN_ADC_BUTTON_R);
          lcd.setCursor(22, 10);
          lcd.print("Ready Position");
          lcd.setCursor(22, 35);
          lcd.print("Release button");
          lcd.setCursor(28, 45);
          lcd.print("to RUN Robot");

          lcd.display();
          lcd.clearDisplay();
        }
        lcd.clearDisplay();
        lcd.drawBitmap(0, 0, xmega_pro, 128, 64, 1);
        lcd.display();
        digitalWrite(led_timer,LOW);digitalWrite(led_fl,LOW);digitalWrite(led_fr,LOW);
        lastmsg_finish = millis();
        lastmillis=millis();counter_Throttle=1;flag_start=0;
        #include "Lintasan_1.h"
        break;
      }
      else if(btn_adcR > 1000) {                       //Lintasan 2
        while(btn_adcR > 1000) {
          btn_adcR = analogRead(PIN_ADC_BUTTON_R);
          lcd.setCursor(22, 10);
          lcd.print("Ready Position");
          lcd.setCursor(22, 35);
          lcd.print("Release button");
          lcd.setCursor(28, 45);
          lcd.print("to RUN Robot");

          lcd.display();
          lcd.clearDisplay();
        }
        lcd.clearDisplay();
        lcd.drawBitmap(0, 0, xmega_pro, 128, 64, 1);
        lcd.display();
        digitalWrite(led_timer,LOW);digitalWrite(led_fl,LOW);digitalWrite(led_fr,LOW);
        lastmsg_finish = millis();
        lastmillis=millis();counter_Throttle=1;flag_start=0;
        #include "Lintasan_2.h"
        break;
      }
      else if(btn_adcR > 450 && btn_adcR < 550) {      //Lintasan 3
        while(btn_adcR > 450 && btn_adcR < 550) {
          btn_adcR = analogRead(PIN_ADC_BUTTON_R);
          lcd.setCursor(22, 10);
          lcd.print("Ready Position");
          lcd.setCursor(22, 35);
          lcd.print("Release button");
          lcd.setCursor(28, 45);
          lcd.print("to RUN Robot");

          lcd.display();
          lcd.clearDisplay();
        }
        lcd.clearDisplay();
        lcd.drawBitmap(0, 0, xmega_pro, 128, 64, 1);
        lcd.display();
        digitalWrite(led_timer,LOW);digitalWrite(led_fl,LOW);digitalWrite(led_fr,LOW);
        lastmsg_finish = millis();
        lastmillis=millis();counter_Throttle=1;flag_start=0;
        #include "Lintasan_3.h"
        break;
      }
    }
    else if(menu==1) {
      if(adcValue[7]>(eep1.R)-range_color && adcValue[7]<(eep1.R)+range_color){hasil_color=1;}        //Red
      else if(adcValue[7]>(eep1.G)-range_color && adcValue[7]<(eep1.G)+range_color){hasil_color=2;}   //Green
      // else if(adcValue[7]>(eep1.B)-range_color-5 && adcValue[7]<(eep1.B)+range_color){hasil_color=3;} //Blue
      // else if(adcValue[7]>(eep1.Y)-range_color && adcValue[7]<(eep1.Y)+range_color){hasil_color=4;}   //Yellow
      else{hasil_color=0;}

      lcd.setCursor(2,2);
      lcd.print(adcValue[7]);
      
      if(hasil_color==1){lcd.setCursor(59,2);lcd.print("RED");}
      else if(hasil_color==2){lcd.setCursor(52,2);lcd.print("GREEN");}
      // else if(hasil_color==3){lcd.setCursor(55,2);lcd.print("BLUE");}
      // else if(hasil_color==4){lcd.setCursor(48,2);lcd.print("YELLOW");}
      
      lcd.setCursor(6, 12);
      lcd.print("SENSOR");
      lcd.setCursor(6, 22);
      lcd.print("RED");
      lcd.setCursor(6, 32);
      lcd.print("GREEN");

      // lcd.setCursor(70, 12);
      // lcd.print("BLUE");
      // lcd.setCursor(70, 22);
      // lcd.print("YELLOW");
      
      if (btn_adcL > 650 && btn_adcL < 750) {
        digitalWrite(buzz,HIGH);
        digitalWrite(led_timer,HIGH);
        delay(100);
        digitalWrite(buzz,LOW);
        digitalWrite(led_timer,LOW);
        delay(50);
        if(set==0){set=0;}
        else{set--;}
      }
      if (btn_adcL > 450 && btn_adcL < 550) {
        digitalWrite(buzz,HIGH);
        digitalWrite(led_timer,HIGH);
        delay(100);
        digitalWrite(buzz,LOW);
        digitalWrite(led_timer,LOW);
        delay(50);
        set++;
        if(set>2){set=2;}
      }
      
      switch(set) {
        case 0:  lcd.setCursor(0,12); lcd.print(">");lcd.setCursor(109,2);lcd.print("0");     break;
        case 1:  lcd.setCursor(0,22); lcd.print(">");lcd.setCursor(109,2);lcd.print(eep1.R);  break;
        case 2:  lcd.setCursor(0,32); lcd.print(">");lcd.setCursor(109,2);lcd.print(eep1.G);  break;
        // case 3:  lcd.setCursor(64,12);lcd.print(">");lcd.setCursor(109,2);lcd.print(eep1.B);  break;
        // case 4:  lcd.setCursor(64,22);lcd.print(">");lcd.setCursor(109,2);lcd.print(eep1.Y);  break;
      }
      
      if (btn_adcL > 1000) {
        while(btn_adcL > 1000){btn_adcL = analogRead(PIN_ADC_BUTTON_L);}
        digitalWrite(buzz,HIGH);
        digitalWrite(led_timer,HIGH);
        delay(100);
        digitalWrite(buzz,LOW);
        digitalWrite(led_timer,LOW);
        delay(50);
        if(set==0){calibrateSensor();}      //Calibrasi Sensor
        else if(set==1){calibrateColor();}  //Calibrasi Red
        else if(set==2){calibrateColor();}  //Calibrasi Green
        // else if(set==3){calibrateColor();}  //Calibrasi Blue
        // else if(set==4){calibrateColor();}  //Calibrasi Yellow
      }

      if (btn_adcR > 1000) {                      //Kembali Menu Utama
        while(btn_adcR > 1000){btn_adcR = analogRead(PIN_ADC_BUTTON_R);}
        digitalWrite(buzz,HIGH);
        digitalWrite(led_timer,HIGH);
        delay(100);
        digitalWrite(buzz,LOW);
        digitalWrite(led_timer,LOW);
        delay(50);
        menu=0;
      }
    }
    else if(menu==2) {
      lcd.setCursor(50, 2);
      sprintf(buff, "PID:%.1d", NUM_PID);
      lcd.print(buff);
      
      lcd.setCursor(6, 12);
      sprintf(buff, "KP:%.3d", eep.Kp[NUM_PID]);
      lcd.print(buff);
      lcd.setCursor(6, 22);
      sprintf(buff, "KI:%.3d", eep.Ki[NUM_PID]);
      lcd.print(buff);
      lcd.setCursor(6, 32);
      sprintf(buff, "KD:%.3d", eep.Kd[NUM_PID]);
      lcd.print(buff);

      lcd.setCursor(70, 12);
      sprintf(buff, "DT:%.3d", eep.DT[NUM_PID]);
      lcd.print(buff);
      lcd.setCursor(70, 22);
      sprintf(buff, "MAX:%.3d", eep.PMax[NUM_PID]);
      lcd.print(buff);
      lcd.setCursor(70, 32);
      sprintf(buff, "MIN:%.3d", eep.PMin[NUM_PID]);
      lcd.print(buff);

      switch(set) {
        case 0: lcd.setCursor(0,12);lcd.print(">");   break;
        case 1: lcd.setCursor(0,22);lcd.print(">");   break;
        case 2: lcd.setCursor(0,32);lcd.print(">");   break;
        case 3: lcd.setCursor(64,12);lcd.print(">");  break;
        case 4: lcd.setCursor(64,22);lcd.print(">");  break;
        case 5: lcd.setCursor(64,32);lcd.print(">");  break;
      }

      if (btn_adcR > 1000) {                      //Kembali Menu Utama
        while(btn_adcR > 1000){btn_adcR = analogRead(PIN_ADC_BUTTON_R);}
        digitalWrite(buzz,HIGH);
        digitalWrite(led_timer,HIGH);
        delay(100);
        digitalWrite(buzz,LOW);
        digitalWrite(led_timer,LOW);
        delay(50);
        menu=0;
        NUM_PID=0;
      }
      if (btn_adcL > 1000) {                      //Nomer PID
        while(btn_adcL > 1000){btn_adcL = analogRead(PIN_ADC_BUTTON_L);}
        digitalWrite(buzz,HIGH);
        digitalWrite(led_timer,HIGH);
        delay(100);
        digitalWrite(buzz,LOW);
        digitalWrite(led_timer,LOW);
        delay(50);
        NUM_PID++;
        if(NUM_PID>5){NUM_PID=1;}
      }
      if (btn_adcL > 650 && btn_adcL < 750) {     //UP_Left
        digitalWrite(buzz,HIGH);
        digitalWrite(led_timer,HIGH);
        delay(100);
        digitalWrite(buzz,LOW);
        digitalWrite(led_timer,LOW);
        delay(50);
        if(set==0){set=0;}
        else{set--;}
      }
      if (btn_adcL > 450 && btn_adcL < 550) {     //Down_Left
        digitalWrite(buzz,HIGH);
        digitalWrite(led_timer,HIGH);
        delay(100);
        digitalWrite(buzz,LOW);
        digitalWrite(led_timer,LOW);
        delay(50);
        if(set>=5){set=5;}
        else{set++;}
      }
      if (btn_adcR > 650 && btn_adcR < 750) {     //UP_Right
        digitalWrite(buzz,HIGH);
        digitalWrite(led_timer,HIGH);
        delay(20);
        digitalWrite(buzz,LOW);
        digitalWrite(led_timer,LOW);
        delay(20);
        if (set == 0) {
          eep.Kp[NUM_PID]++;
          // delay(20);
        }
        else if (set == 1) {
          eep.Ki[NUM_PID]++;
          // delay(20);
        }
        else if (set == 2) {
          eep.Kd[NUM_PID]++;
          // delay(20);
        }
        else if (set == 3) {
          eep.DT[NUM_PID]++;
          // delay(20);
        }
        else if (set == 4) {
          eep.PMax[NUM_PID]++;
          // delay(20);
        }
        else if (set == 5) {
          eep.PMin[NUM_PID]++;
          // delay(20);
        }
      }
      if (btn_adcR > 450 && btn_adcR < 550) {     //Down_Right
        digitalWrite(buzz,HIGH);
        digitalWrite(led_timer,HIGH);
        delay(20);
        digitalWrite(buzz,LOW);
        digitalWrite(led_timer,LOW);
        delay(20);
        if (set == 0) {
          eep.Kp[NUM_PID]--;
          // delay(20);
        }
        else if (set == 1) {
          eep.Ki[NUM_PID]--;
          // delay(20);
        }
        else if (set == 2) {
          eep.Kd[NUM_PID]--;
          // delay(20);
        }
        else if (set == 3) {
          eep.DT[NUM_PID]--;
          // delay(20);
        }
        else if (set == 4) {
          eep.PMax[NUM_PID]--;
          // delay(20);
        }
        else if (set == 5) {
          eep.PMin[NUM_PID]--;
          // delay(20);
        }
      }
      writeEEPROM();
    }

    lcd.display();
    lcd.clearDisplay();
    // lcd.setCursor(0,0);
    // lcd.print(adcValue[13]);
    // lcd.setCursor(0,10);
    // lcd.print(eep.LIMIT_VALUE_SENSOR[13]);
    // lcd.setCursor(25,0);
    // lcd.print(adcValue[10]);
    // lcd.setCursor(25,10);
    // lcd.print(eep.LIMIT_VALUE_SENSOR[10]);
    // lcd.setCursor(50,0);
    // lcd.print(adcValue[7]);
    // lcd.setCursor(50,10);
    // lcd.print(eep.LIMIT_VALUE_SENSOR[7]);
    // lcd.setCursor(75,0);
    // lcd.print(adcValue[3]);
    // lcd.setCursor(75,10);
    // lcd.print(eep.LIMIT_VALUE_SENSOR[3]);
    // lcd.setCursor(100,0);
    // lcd.print(adcValue[0]);
    // lcd.setCursor(100,10);
    // lcd.print(eep.LIMIT_VALUE_SENSOR[0]);
    // lcd.startscrollright(0x00, 0x02);
  }

  lastmsg_finish = millis() - lastmsg_finish;
  unsigned long over = lastmsg_finish % 3600000;
  float menit = int(over / 60000);
  over = over % 60000;
  float detik = int(over / 1000);
  float miliDetik = over % 1000;

  flag_start=1;
  if(flag_stop==1){setMotor(-150,150);delay(6);}
  else if(flag_stop==2){setMotor(150,-150);delay(6);}
  
  setMotor(0,0);
  setMotorFan(0);
  digitalWrite(S0, HIGH);
  digitalWrite(S1, HIGH);
  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  tone(buzz,587);delay(50);
  tone(buzz,659);delay(50);
  tone(buzz,698);delay(100);
  tone(buzz,784);delay(100);
  tone(buzz,880);delay(100);
  tone(buzz,988);delay(100);
  noTone(buzz);
  for (int i = 0; i < 14; i++){select_output(i,HIGH);}
  digitalWrite(PIN_EN_SENSOR, LOW);delay(50);
  digitalWrite(PIN_EN_SENSOR, HIGH);delay(100);
  digitalWrite(PIN_EN_SENSOR, LOW);delay(50);
  digitalWrite(PIN_EN_SENSOR, HIGH);delay(100);
  digitalWrite(PIN_EN_SENSOR, LOW);delay(50);
  digitalWrite(PIN_EN_SENSOR, HIGH);delay(100);
  digitalWrite(PIN_EN_SENSOR, LOW);
  for (int i = 0; i < 14; i++){select_output(i,LOW);}
  Line=black;

  while (1) {
    lcd.clearDisplay();
    lcd.drawBitmap(0, 0, finish_xmega_pro, 127, 35, 1);
    lcd.fillRect(13, 38, 100, 2, WHITE);
    lcd.fillRect(13, 60, 100, 2, WHITE);
    lcd.setTextSize(2);
    // lcd.setCursor(52, 40);
    // sprintf(buff, "%.2d", lastmsg);
    // lcd.print(buff);
    lcd.setCursor(16, 43);
    lcd.print(menit,0);
    lcd.print(":");
    if(detik<10){ lcd.print("0"); }
    lcd.print(detik,0);
    lcd.print(",");
    lcd.print(miliDetik,0);
    lcd.setTextSize(1);

    lcd.display();
    btn_adcR = analogRead(PIN_ADC_BUTTON_R);
    if (btn_adcR > 1000) {
      while (btn_adcR > 1000) {
        btn_adcR = analogRead(PIN_ADC_BUTTON_R);
        delay(100);
      }
      break;
    }
  }
}