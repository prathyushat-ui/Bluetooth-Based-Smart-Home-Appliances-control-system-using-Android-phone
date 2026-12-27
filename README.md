# Bluetooth-Based-Smart-Home-Appliances-control-system-using-Android-phone
To Implement Bluetooth - based home appliances control system using  LPC2129 microcontroller ,HC-05 bluetooth module which connects Android and lpc2129 through UART0

NOTE: In Program BULB and FAN considered as ACTIVE LOW LEDs , while connecting to AC devices use TRIAC CKT(Consider this as ACTIVE HIGH). There are some required changes needed in program while connecting TRIAC CKT
      remove : IOSET0=BULB|FAN;
      swap :   IOCLR0=BULB with IOSET0=BULB and similar to FAN
