setMode(fire_fighting);         //pengaturan jenis mode yg digunakan (mazesolving / transporter / fire_fighting)
setTeamName(" X-megaPro");      //tulis nama tim anda disini dan akan ditampilkan di lcd (nama Tim maksimal 10 huruf)
setMotorType(X16R);             //pengaturan jenis motor yang digunakan (X16R / X25R)
sensor(full);                   //pengaturan sensor yg digunakan (full / front)
linecolor(black);               //pengaturan warna garis pada track (black / white)
PID(0);                         //pengaturan nomer PID yg digunakan. jika PID=0 adalah autoPID, PID=1-5 adalah sesuai settingan pada menu PID pada robot
setSensorSensivity(40);         //pengaturan sensitivitas pada sensor saat kalibrasi sensor
setLineFailure(ON,50);          //pengaturan nilai line failure untuk proteksi ketika terjadi robot error mengikuti garis. (OFF / ON, timer keluar garis)
setMaxTurnSpeed(150);           //pengaturan max speed saat belok left/right
setDiameterRoda(3.7);           //pengaruean panjang diameter roda robot yang digunakan. satuan centimeter
setThrottleMotor(4,3,1);        //pengaturan respon pengendali kecepatan motor. Aturlah pada saat speed 200 (Speed Awal, Speed Kelipatan, Timer Kelipatan)
setSpeedRem(150);               //pengaturan speed rem / backbreak
setKalibrasiBelok(8.8,8.8);     //pengaturan kalibrasi program belok with sensor encoder (Speed Kiri,Speed Kanan)
setKalibrasiBelok2(1.37,1.365); //pengaturan kalibrasi program belok2 tanpa sensor encoder (Speed Kiri,Speed Kanan)
// ffspeed(2,0);                   //pengaturan robot bergerak maju cenderung ke kiri/kanan. jika robot cenderung kekiri maka nilai speed kanan > 0 dan sebaliknya. ffspeed(Speed Kiri, Speed Kanan);
// bbspeed(0,0);                   //pengaturan robot bergerak mundur cenderung ke kiri/kanan. jika robot cenderung kekiri maka nilai speed kanan > 0 dan sebaliknya. bbspeed(Speed Kiri, Speed Kanan);
setRangeColor(70);              //pengaturan batas range pembacaan sensor warna.