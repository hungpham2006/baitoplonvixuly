/*
File:   control.h
Dieu khien : AUTO / THU CONG, PWM quat, hen gio, canh bao, mat khau, xu ly phim va menu
*/

#ifndef control_h
#define control_h

#include "main.h"

// bang gioi han / buoc / mac dinh cua cac thong so (chi so = TOCDO..KCACH)
extern const unsigned char CF_MIN[6];
extern const unsigned char CF_MAX[6];
extern const unsigned char CF_BUOC[6];
extern const unsigned char CF_MD[6];

// ---- PWM quat (RC1 / CCP2) ----
void PWM_Init(void);                            // cung cau hinh Timer2 (ngat 1ms)
void PWM_Set_Duty(unsigned char duty);
unsigned char PWM_Map(unsigned char d);

// ---- che do / cam bien ----
void Cam_Bien_Dong_Bo(void);
void Dat_Che_Do(unsigned char m, unsigned char q);      // doi che do, KHONG co hieu ung
void Chuyen_Che_Do(unsigned char m, unsigned char q);  // doi che do do nguoi dung chon (co danh dau hieu ung)

// ---- dieu khien quat ----
void Dieu_Khien_Quat(void);
void Doi_Quat(void);                            // cam ung tay (chi AUTO)

// ---- canh bao ----
void Xet_Nguoi_Gan(void);
void Canh_Bao(void);                            // buzzer, goi moi 100ms
void Den_Canh_Bao(void);                        // 2 LED

// ---- hen gio ----
void Tick_1s(void);                             // goi moi khi DS1302 sang giay moi

// ---- phim / menu / mat khau ----
void Xu_Ly_Phim(unsigned char k);

#endif /* CONTROL_H */
