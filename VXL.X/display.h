/*
File:   display.h
LCD 16x2 : dieu khien LCD, man hinh chinh, menu, thong bao, hieu ung
*/

#ifndef display_h
#define display_h

#include "main.h"

void Bao(unsigned char loai);                   // dat thong bao TB_xxx len LCD (chi goi tu main, khong goi trong ngat)

void LCD_Init(void);
void LCD_Xoa(void);                             // xoa LCD + bo nho dem

void Hieu_Ung_Khoi_Dong(void);                  // hieu ung INSTALLING luc bat nguon
void Hieu_Ung_Che_Do(unsigned char tu_dong);    // 1 = vao AUTO, 0 = vao MANUAL

void LCD_Ve(void);                              // ve man hinh theo man_hinh / thong bao hien tai

unsigned char So_Muc(void);                     // so muc cua danh sach menu dang hien (dung khi cuon menu)

#endif /* DISPLAY_H */
