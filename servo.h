#include <Servo.h>

Servo servo[2];
#define capit       0   //22
#define lengan      1   //42

int servo_pin[2]={22,42};
int val_old[2],val_new[2],Xspeed;
unsigned char max_address=2;    // max addres chanel servo=3

const int transporter_lengan_0=900;     //transporter standby / up
const int transporter_lengan_1=1600;    //transporter down
const int transporter_lengan_2=1750;    //transporter down
const int transporter_lengan_3=1800;    //transporter down

const int transporter_capit_0=980;    //transporter capit kiri close
const int transporter_capit_1=1580;    //transporter capit kanan close
const int transporter_capit_2=1580;    //transporter capit kanan close

void write_lengan(byte speed_servo) {
  if(speed_servo>=20){speed_servo=20;}
  Xspeed=map(speed_servo,0,20,1500,50);
  if(val_old[0]<val_new[0]) {
    for(val_old[0];val_old[0]<=val_new[0];val_old[0]++) {
      servo[0].writeMicroseconds(val_old[0]);
      delayMicroseconds(Xspeed);
    }
  }
  else if(val_old[0]>val_new[0]) {
    for(val_old[0];val_old[0]>=val_new[0];val_old[0]--) {
      servo[0].writeMicroseconds(val_old[0]);
      delayMicroseconds(Xspeed);
    }
  }
}
void write_capit(byte speed_servo) {
  if(speed_servo>=20){speed_servo=20;}
  Xspeed=map(speed_servo,0,20,1500,50);
  if(val_old[1]<val_new[1]) {
    for(val_old[1];val_old[1]<=val_new[1];val_old[1]++) {
      servo[1].writeMicroseconds(val_old[1]);
      delayMicroseconds(Xspeed);
    }
  }
  else if(val_old[1]>val_new[1]) {
    for(val_old[1];val_old[1]>=val_new[1];val_old[1]--) {
      servo[1].writeMicroseconds(val_old[1]);
      delayMicroseconds(Xspeed);
    }
  }
}
void transporter_lengan(byte kondisi,byte speed_servo) {
  if(kondisi==1){val_new[lengan]=transporter_lengan_1;}
  else if(kondisi==2){val_new[lengan]=transporter_lengan_2;}
  else if(kondisi==3){val_new[lengan]=transporter_lengan_3;}
  else{val_new[lengan]=transporter_lengan_0;}
  write_lengan(speed_servo);
}
void transporter_capit(byte kondisi,byte speed_servo) {
  if(kondisi==1){val_new[lengan]=transporter_capit_1;}
  else if(kondisi==2){val_new[lengan]=transporter_capit_2;}
  else{val_new[lengan]=transporter_capit_0;}
  write_lengan(speed_servo);
}
bool transporter_init() {
  for (int i=0;i<max_address;i++){servo[i].attach(servo_pin[i]);}
  transporter_lengan(0,20);
  transporter_capit(0,20);
}