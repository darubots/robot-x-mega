/******************************************************************************************
 linecolor(black); //black or white

 sensor(full); //full :use 14 sensor
                //front: :use 8 sensor front

 SENSOR ROBOT  |  o   o   o   o   o   o   o   o   o   o   o   o   o   o   |
 NUMBER SENSOR |  1   2   3   4   5   6   7   8   9   10  11  12  13  14  |

 sensor diisi:
       fl1    |  o   _   _   _   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 1 passes the line after sensor 1 detects the line at the intersection
       fl=fl2 |  _   _   o   o   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 3 and 4 passes the line after sensor 3 and 4 detects the line at the intersection
       fl3    |  _   o   o   _   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 2 and 3 passes the line after sensor 2 and 3 detects the line at the intersection
       fl4    |  _   o / o   _   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 2 and 3 passes the line after sensor 2/3 detects the line at the intersection
       flx    |  o / o / o   _   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 1,2 and 3 passes the line after sensor 1/2/3 detects the line at the intersection
       fr1    |  _   _   _   _   _   _   _   _   _   _   _   _   _   o   | : stop when sensors 14 passes the line after sensor 14 detects the line at the intersection
       fr=fr2 |  _   _   _   _   _   _   _   _   _   _   o   o   _   _   | : stop when sensors 11 and 12 passes the line after sensor 11 and 12 detects the line at the intersection
       fr3    |  _   _   _   _   _   _   _   _   _   _   _   o   o   _   | : stop when sensors 12 and 13 passes the line after sensor 12 and 13 detects the line at the intersection
       fr4    |  _   _   _   _   _   _   _   _   _   _   _   o / o   _   | : stop when sensors 12 and 13 passes the line after sensor 12/13 detects the line at the intersection
       frx    |  _   _   _   _   _   _   _   _   _   _   _   o / o / o   | : stop when sensors 12,13 and 14 passes the line after sensor 12/13/14 detects the line at the intersection
       ff1    |  o / o   _   _   _   _   _   _   _   _   _   _   o / o   | : stop when sensors 1 and 14 passes the line after sensor 1/2 and 13/14 detects the line at the intersection
       ff=ff2 |  _   _   o / o   _   _   _   _   _   _   o / o   _   _   | : stop when sensors 3 and 12 passes the line after sensor 3/4 and 11/12 detects the line at the intersection
       ff3    |  _   o / o   _   _   _   _   _   _   _   _   o / o   _   | : stop when sensors 2 and 13 passes the line after sensor 2/3 and 12/13 detects the line at the intersection
       ffx    |  o / o / o   _   _   _   _   _   _   _   _   o / o / o   | : stop when sensors 1 and 14 passes the line after sensor 1/2/3 and 12/13/14 detects the line at the intersection

       fs1    |  o   _   _   _   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 1 passes the line after sensor 1 detects the line at the intersection
       fs2    |  _   o   _   _   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 2 passes the line after sensor 2 detects the line at the intersection
       fs3    |  _   _   o   _   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 3 passes the line after sensor 3 detects the line at the intersection
       fs4    |  _   _   _   o   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 4 passes the line after sensor 4 detects the line at the intersection
       fs5    |  _   _   _   _   o   _   _   _   _   _   _   _   _   _   | : stop when sensors 5 passes the line after sensor 5 detects the line at the intersection
       fs6    |  _   _   _   _   _   o   _   _   _   _   _   _   _   _   | : stop when sensors 6 passes the line after sensor 6 detects the line at the intersection
       fs7    |  _   _   _   _   _   _   o   _   _   _   _   _   _   _   | : stop when sensors 7 passes the line after sensor 7 detects the line at the intersection
       fs8    |  _   _   _   _   _   _   _   o   _   _   _   _   _   _   | : stop when sensors 8 passes the line after sensor 8 detects the line at the intersection
       fs9    |  _   _   _   _   _   _   _   _   o   _   _   _   _   _   | : stop when sensors 9 passes the line after sensor 9 detects the line at the intersection
       fs10   |  _   _   _   _   _   _   _   _   _   o   _   _   _   _   | : stop when sensors 10 passes the line after sensor 10 detects the line at the intersection
       fs11   |  _   _   _   _   _   _   _   _   _   _   o   _   _   _   | : stop when sensors 11 passes the line after sensor 11 detects the line at the intersection
       fs12   |  _   _   _   _   _   _   _   _   _   _   _   o   _   _   | : stop when sensors 12 passes the line after sensor 12 detects the line at the intersection
       fs13   |  _   _   _   _   _   _   _   _   _   _   _   _   o   _   | : stop when sensors 13 passes the line after sensor 13 detects the line at the intersection
       fs14   |  _   _   _   _   _   _   _   _   _   _   _   _   _   o   | : stop when sensors 14 passes the line after sensor 14 detects the line at the intersection

       sl1    |  o   _   _   _   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 1 detects the line
       sl=sl2 |  _   _   o   o   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 3 and 4 detects the line
       sl3    |  _   o   o   _   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 2 and 3 detects the line
       sl4    |  _   o / o   _   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 2/3 detects the line
       slx    |  o / o / o   _   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 1/2/3 detects the line
       sr1    |  _   _   _   _   _   _   _   _   _   _   _   _   _   o   | : stop when sensors 14 detects the line
       sr=sr2 |  _   _   _   _   _   _   _   _   _   _   o   o   _   _   | : stop when sensors 11 and 12 detects the line
       sr3    |  _   _   _   _   _   _   _   _   _   _   _   o   o   _   | : stop when sensors 12 and 13 detects the line
       sr4    |  _   _   _   _   _   _   _   _   _   _   _   o / o   _   | : stop when sensors 12/13 detects the line
       srx    |  _   _   _   _   _   _   _   _   _   _   _   o / o / o   | : stop when sensors 12/13/14 detects the line
       sf1    |  o / o   _   _   _   _   _   _   _   _   _   _   o / o   | : stop when sensors 1/2 and 13/14 detects the line
       sf=sf2 |  _   _   o / o   _   _   _   _   _   _   o / o   _   _   | : stop when sensors 3/4 and 11/12 detects the line
       sf3    |  _   o / o   _   _   _   _   _   _   _   _   o / o   _   | : stop when sensors 2/3 and 12/13 detects the line
       sfx    |  o / o / o   _   _   _   _   _   _   _   _   o / o / o   | : stop when sensors 1/2/3 and 12/13/14 detects the line
      
       ss1    |  o   _   _   _   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 1 detects the line
       ss2    |  _   o   _   _   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 2 detects the line
       ss3    |  _   _   o   _   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 3 detects the line
       ss4    |  _   _   _   o   _   _   _   _   _   _   _   _   _   _   | : stop when sensors 4 detects the line
       ss5    |  _   _   _   _   o   _   _   _   _   _   _   _   _   _   | : stop when sensors 5 detects the line
       ss6    |  _   _   _   _   _   o   _   _   _   _   _   _   _   _   | : stop when sensors 6 detects the line
       ss7    |  _   _   _   _   _   _   o   _   _   _   _   _   _   _   | : stop when sensors 7 detects the line
       ss8    |  _   _   _   _   _   _   _   o   _   _   _   _   _   _   | : stop when sensors 8 detects the line
       ss9    |  _   _   _   _   _   _   _   _   o   _   _   _   _   _   | : stop when sensors 9 detects the line
       ss10   |  _   _   _   _   _   _   _   _   _   o   _   _   _   _   | : stop when sensors 10 detects the line
       ss11   |  _   _   _   _   _   _   _   _   _   _   o   _   _   _   | : stop when sensors 11 detects the line
       ss12   |  _   _   _   _   _   _   _   _   _   _   _   o   _   _   | : stop when sensors 12 detects the line
       ss13   |  _   _   _   _   _   _   _   _   _   _   _   _   o   _   | : stop when sensors 13 detects the line
       ss14   |  _   _   _   _   _   _   _   _   _   _   _   _   _   o   | : stop when sensors 14 detects the line
      
 line(sensor,speed,backbrake);  //the robot follows the line and stops until the sensor detects the line
      speed 0~255
      backbrake -500~500

 linecount(counter,sensor,speed,backbrake); //the robot follows the line and stops until the number of branches is detected by the robot's sensor.
      counter 0~100       (counter adalah banyaknya percabangan yang akan di deteksi oleh sensor robot)
      speed 0~255
      backbrake -500~500

 linesoft(sensor,speedfast,backbrake,distance); //the robot follows the line (max speed) for a specified distance and stops until the sensor detects the line (low speed) (with sensor encoder)
      speedfast 0~255
      backbrake -500~500
      distance 0~1000 cm (with sensor encoder)

 linesoft2(sensor,speedfast,backbrake,distance,speedslow); //the robot follows the line (fast speed) for a specified distance and stops until the sensor detects the line (low speed) (with sensor encoder)
      speedfast 0~255
      backbrake -500~500
      distance 0~1000 cm (with sensor encoder)
      speedlow 0~255

 left(left speed,right speed,backbrake); //After detecting the Sensor 3, it stops (same as left2)
       left1  -> After detecting the Sensor 1, it stops
       left2  -> After detecting the Sensor 2, it stops
       left3  -> After detecting the Sensor 3, it stops (same as left)
       left4  -> After detecting the Sensor 4, it stops
       left5  -> After detecting the Sensor 5, it stops
       left6  -> After detecting the Sensor 6, it stops
       left7  -> After detecting the Sensor 7, it stops
       left8  -> After detecting the Sensor 8, it stops
       left9  -> After detecting the Sensor 9, it stops
       left10 -> After detecting the Sensor 10, it stops
       left11 -> After detecting the Sensor 11, it stops
       left12 -> After detecting the Sensor 12, it stops
       left13 -> After detecting the Sensor 13, it stops
       left14 -> After detecting the Sensor 14, it stops

      left speed 0~255
      right speed 0~255
      backbrake -500~500

 right(left speed,right speed,backbrake); //After detecting the Sensor 12, it stops (same as right12)
       right1  -> After detecting the Sensor 1, it stops
       right2  -> After detecting the Sensor 2, it stops
       right3  -> After detecting the Sensor 3, it stops
       right4  -> After detecting the Sensor 4, it stops
       right5  -> After detecting the Sensor 5, it stops
       right6  -> After detecting the Sensor 6, it stops
       right7  -> After detecting the Sensor 7, it stops
       right8  -> After detecting the Sensor 8, it stops
       right9  -> After detecting the Sensor 9, it stops
       right10 -> After detecting the Sensor 10, it stops
       right11 -> After detecting the Sensor 11, it stops
       right12 -> After detecting the Sensor 12, it stops (same as right)
       right13 -> After detecting the Sensor 13, it stops
       right14 -> After detecting the Sensor 14, it stops

      left speed 0~255
      right speed 0~255
      backbrake -500~500

 belok(degree);   //turn with sensor encoder
       -45 -> Robot turn left at an angle 45 degrees
       -90 -> Robot turn left at an angle 90 degrees
       45  -> Robot turn right at an angle 45 degrees
       90  -> Robot turn right at an angle 90 degrees

      degree -360~360

 belok2(degree);   //turn with timer
       -45 -> Robot turn left at an angle 45 degrees
       -90 -> Robot turn left at an angle 90 degrees
       45  -> Robot turn right at an angle 45 degrees
       90  -> Robot turn right at an angle 90 degrees

      degree -180~180

 linecm(speed,distance,backbrake);  //the robot follows the line as long as the distance is input (with sensor encoder)
      speed 0~255
      distance 0~1000 cm
      backbrake -500~500

 linecm2(speed,distance,backbrake);  //the robot follows the line as long as the distance is input (with timer)
      speed 0~255
      distance 0~1000 cm
      backbrake -500~500

 linedelay(speed,timer,backbrake);  //the robot follows the line as long as the timer is input
      speed 0~255
      timer 0~35000 ms  
      backbrake -500~500

 lostline(speed,backbrake); //the robot follows the line until the sensor detects a white background
      speed 0~255
      backbrake -500~500
      
 lostline2(speed,backbrake,missing line time); //the robot follows the line until the sensor detects a white background and the robot forward no follows the line as long the timer is input
      missinglinetime 0~200
      speed 0~255
      backbrake -500~500

 findline(left speed,right speed,backbrake); //robot from a white background until the sensor detects a line
      speed 0~255
      backbrake -500~500

 motor(left speed,right speed,timer); //robot moves forward/backward/left/right for a specific time without detecting line (with timer)
      left speed -255~255
      right speed -255~255
      timer 0~35000 ms

 motorcm(left speed,right speed,timer); //robot moves forward/backward/left/right for a specific time without detecting line (with sensor encoder)
      left speed -255~255
      right speed -255~255
      timer 0~35000 ms
 
 centerline();  //memposisikan robot di tengah garis.

 next; //pause the robot operation, The robot operates again after pressing the START button. (Stop as BRAKE mode)

 rem(timer);  //robot berhenti sesaat sampai timer yang ditentukan

 test_belok();  //untuk mengkalibrasi belok timer (settingan ada di setting.h)

 test_belok2();  //untuk mengkalibrasi belok2 timer (settingan ada di setting.h)

 ////////////////////////////////////////////////////////////////////UPGRATE GRIPER////////////////////////////////////////////////////////////////////
 ambiltime(speed);                          //robot standby mengambil objek dan berjalan mengikuti garis hingga sensor menemukan percabangan atau hingga garis putus
      speed 0~255
 
 ambiltime(speed,timer,backbrake);          //robot standby mengambil objek dan berjalan mengikuti garis hingga timer yg ditentukan
      speed 0~255
      timer 0~35000 ms
      backbrake -500~500

 ambiltime2(left speed,right speed,timer);  //robot standby mengambil objek dan berjalan mengikuti garis hingga timer yg ditentukan
      left speed -255~255
      right speed -255~255
      timer 0~35000 ms

 ambilcm(speed,distance,backbrake);          //robot standby mengambil objek dan berjalan mengikuti garis hingga jarak yg ditentukan (with sensor encoder)
      speed 0~255
      distance 0~1000 cm
      backbrake -500~500

 ambilcm(speed,distance,backbrake);          //robot standby mengambil objek dan berjalan mengikuti garis hingga jarak yg ditentukan
      speed 0~255
      distance 0~1000 cm
      backbrake -500~500

 tumpuk();                                  //robot berhenti dan meletakkan objek
 /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
 
 ////////////////////////////////////////////////////////////////////UPGRATE FIRE FIGHTING////////////////////////////////////////////////////////////////////
 readcolor(speed fan,timer);                //robot berhenti dan mendeteksi sensor warna, jika merah maka tiup lilin dan jika hijau led menyala
      speed fan 0~255
      timer 0~35000 ms

 motorfan(speed fan,timer);                 //robot berhenti dan menyalakan motor fan hingga timer yg ditentukan
      speed fan 0~255
      timer on 0~35000
 
 led(counter,timer on,timer off);           //robot berhenti dan menyalakan led hingga timer yg ditentukan
      counter 0~100
      timer on 0~35000
      timer off 0~35000

 /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////