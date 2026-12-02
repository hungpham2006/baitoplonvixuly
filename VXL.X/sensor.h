/*
File:   sensor.h
Cam bien : DS1302 (dong ho thoi gian thuc), DHT11 (nhiet do), HC-SR04 (khoang cach), FC-51 (cam ung tay)
*/

#ifndef sensor_h
#define sensor_h

#include "main.h"

// ---- DS1302 ----
void RTC_Init(void);                                        // CHI DOC gio, khong tu ghi gio
void RTC_Doc(void);                                         // doc gio + ngay (burst)
void RTC_Cap_Nhat(void);                                    // goi moi 100ms, cong giay moi vao T_cho
void RTC_Ghi(unsigned char h, unsigned char m);             // dat gio:phut
void RTC_Ghi_Ngay(unsigned char d, unsigned char mo, unsigned char y);   // dat ngay/thang/nam

// ---- DHT11 ----
unsigned char DHT_Doc(void);                                // 1 = doc duoc (nhiet do trong dht_t)
void Do_Nhiet_Do(void);                                     // do 1 lan, cap nhat nhiet_do / dht_ok

// ---- HC-SR04 ----
unsigned int Do_Khoang_Cach(void);                          // cm ; 999 = khong hop le

// ---- FC-51 ----
// Tra ve 1 neu co tay hop le (da loc chong nhan doi T_VAY).
// cho_phep = 0 : van xoa co bao nhung KHONG tra ve 1 (dung o che do THU CONG)
unsigned char FC51_Co_Tay(unsigned char cho_phep);

#endif /* SENSOR_H */
