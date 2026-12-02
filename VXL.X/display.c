/*
File:   display.c
Dieu khien LCD 16x2 (4 bit), man hinh chinh, menu, nhap so, mat khau, thong bao, hieu ung
*/

#include "main.h"
#include "display.h"
#include "control.h"        // CF_MIN / CF_MAX dung de ve thanh muc
#include "sensor.h"

//==================================================
// BANG HANG HIEN THI (nam trong flash)
//==================================================
const char TIEU_DE[6][16] =
{
    "", "TOC DO QUAT", "", "NGUONG BAT QUAT", "BAO DONG NHIET", "BAO KHOANG CACH"
};

// ten muc: MENU 0..3, CHEDO 4..5, THUCONG 6..8, CAIDAT 9..13
const char TEN[14][9] =
{
    "CHE DO", "TOC DO", "HEN GIO", "CAI DAT",
    "AUTO", "THU CONG",
    "QUAT", "CB KC", "CB ND",
    "NG.QUAT", "BAO ND", "BAO KC", "DONG HO", "NGAY"
};

// cac giai doan cua hieu ung INSTALLING (15 ky tu, o cot 15 la canh quat quay)
const char KD_STAGE[5][16] =
{
    "INSTALL DRIVER ",
    "LOAD SENSORS   ",
    "SYNC CLOCK     ",
    "INIT MOTOR     ",
    "INSTALL DONE!  "
};

// ky tu tu tao 5x8 (nap vao CGRAM luc khoi dong)
const unsigned char symbol[8][8] =
{
    {0x04,0x0A,0x0A,0x0A,0x0E,0x1F,0x1F,0x0E},   // 0 : nhiet ke
    {0x04,0x04,0x04,0x1F,0x04,0x04,0x04,0x00},   // 1 : canh quat dang +
    {0x00,0x11,0x0A,0x04,0x0A,0x11,0x00,0x00},   // 2 : canh quat dang x
    {0x1F,0x0E,0x04,0x04,0x0A,0x11,0x1F,0x00},   // 3 : dong ho cat (hen gio)
    {0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10},   // 4 : thanh 1/5
    {0x18,0x18,0x18,0x18,0x18,0x18,0x18,0x18},   // 5 : thanh 2/5
    {0x1C,0x1C,0x1C,0x1C,0x1C,0x1C,0x1C,0x1C},   // 6 : thanh 3/5
    {0x1E,0x1E,0x1E,0x1E,0x1E,0x1E,0x1E,0x1E}    // 7 : thanh 4/5
};

//==================================================
// BIEN RIENG CUA LCD
//==================================================
char buf[17];                   // bo dem 1 dong LCD
char dong_lcd[2][16];           // noi dung LCD dang hien (chi ghi o thay doi)

//==================================================
// BAO THONG BAO LEN LCD (chi goi tu chuong trinh chinh, khong goi trong ngat)
//==================================================
void Bao(unsigned char loai)
{
    tb_loai = loai;
    tb_cnt  = TB_THOI_GIAN;
    can_ve  = 1;
}

//==================================================
// LCD 16x2 - CHE DO 4 BIT
// D4 = RD4, D5 = RC7, D6 = RC6, D7 = RC5 (4 chan nam o 2 port khac nhau)
//==================================================
void LCD_4Bit(unsigned char n)
{
    LCD_D4 = (n & 0x10) ? 1 : 0;
    LCD_D5 = (n & 0x20) ? 1 : 0;
    LCD_D6 = (n & 0x40) ? 1 : 0;
    LCD_D7 = (n & 0x80) ? 1 : 0;

    LCD_EN = 1;
    __delay_us(2);
    LCD_EN = 0;
    __delay_us(2);
}

void LCD_Send(unsigned char data, unsigned char rs)
{
    LCD_RS = rs ? 1 : 0;
    LCD_RW = 0;
    LCD_4Bit(data);
    LCD_4Bit((unsigned char)(data << 4));
    __delay_us(40);
}

// bo nho dem man hinh = man hinh trong
void LCD_XoaBuf(void)
{
    unsigned char i;

    for(i = 0; i < 16; i++)
    {
        dong_lcd[0][i] = ' ';
        dong_lcd[1][i] = ' ';
    }
}

void LCD_Init(void)
{
    unsigned char i;

    LCD_RS = 0;
    LCD_RW = 0;
    LCD_EN = 0;

    __delay_ms(50);

    LCD_4Bit(0x30);
    __delay_ms(5);
    LCD_4Bit(0x30);
    __delay_us(150);
    LCD_4Bit(0x30);
    __delay_us(150);
    LCD_4Bit(0x20);                 // vao che do 4 bit
    __delay_us(150);

    LCD_Send(0x28, 0);              // 4 bit, 2 dong, 5x8
    LCD_Send(0x0C, 0);              // bat hien thi, tat con tro
    LCD_Send(0x01, 0);              // xoa man hinh
    __delay_ms(2);
    LCD_Send(0x06, 0);              // tu dong tang dia chi

    LCD_Send(0x40, 0);              // nap ky tu tu tao vao CGRAM
    for(i = 0; i < 64; i++)
        LCD_Send(symbol[i >> 3][i & 7], 1);

    LCD_XoaBuf();
}

// xoa LCD va dong bo bo nho dem
void LCD_Xoa(void)
{
    LCD_Send(0x01, 0);
    __delay_ms(2);
    LCD_XoaBuf();
}

// ghi truc tiep 1 ky tu (dung cho hieu ung)
void LCD_Ky_Tu(unsigned char row, unsigned char col, unsigned char c)
{
    LCD_Send((unsigned char)(0x80 | (row ? 0x40 : 0x00) | col), 0);
    LCD_Send(c, 1);
}

// ghi truc tiep 1 chuoi (dung cho hieu ung)
void LCD_Chuoi(unsigned char row, unsigned char col, const char *s)
{
    LCD_Send((unsigned char)(0x80 | (row ? 0x40 : 0x00) | col), 0);
    while(*s)
    {
        LCD_Send((unsigned char)*s, 1);
        s++;
    }
}

//==================================================
// HIEU UNG CHUNG : "sao choi" quet 2 hang tu 2 dau (de len noi dung cu, sau do man hinh trong)
//   hang tren chay tu trai sang phai, hang duoi chay tu phai sang trai
//==================================================
void Quet_Cong_Nghe(unsigned char cham)     // cham = so ms moi buoc (lon hon -> quet cham hon)
{
    unsigned char i, j;

    for(i = 0; i < 18; i++)
    {
        if(i < 16)
        {
            LCD_Ky_Tu(0, i, 0xFF);
            LCD_Ky_Tu(1, (unsigned char)(15 - i), 0xFF);
        }
        if(i >= 2)                              // duoi sao choi : xoa 2 o phia sau
        {
            LCD_Ky_Tu(0, (unsigned char)(i - 2), ' ');
            LCD_Ky_Tu(1, (unsigned char)(17 - i), ' ');
        }
        for(j = 0; j < cham; j++)
            __delay_ms(1);
    }
}

//==================================================
// HIEU UNG KHOI DONG "INSTALLING" (~4 giay, cung la thoi gian cho DHT11 on dinh)
//   1) quet khoi 2 hang
//   2) "INSTALLING..." hien dan cham
//   3) cac giai doan : INSTALL DRIVER / LOAD SENSORS / SYNC CLOCK / INIT MOTOR / INSTALL DONE!
//      thanh tien trinh chay kem 1% -> 100%, canh quat quay o goc phai
//   4) xong : 2 tieng bip + nhap nhay
//==================================================
void Hieu_Ung_Khoi_Dong(void)
{
    unsigned char i, pc, stg, stg_cu, steps, cell, sub;

    // ---- 1) quet khoi ----
    Quet_Cong_Nghe(8);

    // ---- 2) INSTALLING... ----
    LCD_Chuoi(0, 3, "INSTALLING");
    for(i = 0; i < 3; i++)
    {
        LCD_Ky_Tu(0, (unsigned char)(13 + i), '.');
        __delay_ms(150);
    }
    __delay_ms(100);
    LCD_Chuoi(0, 0, "                ");

    // ---- 3) tien trinh 1% .. 100% ----
    stg_cu = 255;
    for(pc = 1; pc <= 100; pc++)
    {
        stg = (pc >= 100) ? 4 : (unsigned char)((pc - 1) / 25);
        if(stg != stg_cu)                           // doi giai doan -> doi chu o hang tren
        {
            stg_cu = stg;
            LCD_Chuoi(0, 0, KD_STAGE[stg]);
        }

        steps = (unsigned char)((unsigned int)pc * 3 / 5);      // 0..60 (12 o x 5 muc)
        if(steps > 0)
        {
            cell = (unsigned char)((steps - 1) / 5);            // 0..11
            sub  = (unsigned char)((steps - 1) % 5 + 1);        // 1..5
            LCD_Ky_Tu(1, cell, (unsigned char)((sub >= 5) ? 0xFF : (3 + sub)));
        }

        LCD_Send(0xC0 | 12, 0);                                 // phan tram o cuoi hang duoi
        LCD_Send((unsigned char)((pc >= 100) ? '1' : ' '), 1);
        LCD_Send((unsigned char)((pc >= 10) ? ('0' + (pc / 10) % 10) : ' '), 1);
        LCD_Send((unsigned char)('0' + pc % 10), 1);
        LCD_Send('%', 1);

        if(pc < 100 && (pc % 3) == 0)                           // canh quat quay
            LCD_Ky_Tu(0, 15, (unsigned char)(1 + ((pc / 3) & 1)));

        __delay_ms(22);
        if((pc % 25) == 0)                                      // dung nhe moi khi xong 1 giai doan
            __delay_ms(120);
    }
    LCD_Ky_Tu(0, 15, ' ');
    __delay_ms(150);

    // ---- 4) xong : 2 tieng bip + nhap nhay ----
    BUZZ = 1;
    __delay_ms(80);
    BUZZ = 0;
    __delay_ms(60);
    BUZZ = 1;
    __delay_ms(80);
    BUZZ = 0;

    for(i = 0; i < 2; i++)
    {
        LCD_Send(0x08, 0);                  // tat hien thi
        __delay_ms(110);
        LCD_Send(0x0C, 0);                  // bat hien thi
        __delay_ms(150);
    }
    __delay_ms(150);
    LCD_Xoa();
}

//==================================================
// HIEU UNG DOI CHE DO (~1 giay)
//   AUTO   :  <fan> SYSTEM MODE <fan>
//               **  AUTO MODE ON  **
//   MANUAL :  >    SYSTEM MODE    <
//               ## MANUAL MODE ON ##
//   Cuoi hieu ung : xoa sach LCD + dong bo bo nho dem (xem Chuyen_Che_Do ve lai ngay)
//   Thoi gian: quet ~150ms + go chu ~375ms + giu ~440ms = ~1 giay
//==================================================
void Hieu_Ung_Che_Do(unsigned char tu_dong)
{
    unsigned char i, c2, l, r, d1, d2;
    const char *t1;
    const char *t2;

    t1 = "SYSTEM MODE";                     // 11 ky tu, dat o cot 2..12
    if(tu_dong)
    {
        t2 = "AUTO MODE ON";                // 12 ky tu, cot 2..13
        c2 = 2;
    }
    else
    {
        t2 = "MANUAL MODE ON";              // 14 ky tu, cot 1..14
        c2 = 1;
    }

    Quet_Cong_Nghe(8);                      // quet sach man hinh cu (~150ms)

    // ---- hang tren : go tung chu + bieu tuong 2 goc ----
    for(i = 0; t1[i]; i++)
    {
        LCD_Ky_Tu(0, (unsigned char)(2 + i), (unsigned char)t1[i]);
        if(tu_dong)
        {
            l = (unsigned char)(1 + (i & 1));           // canh quat quay
            r = (unsigned char)(1 + ((i + 1) & 1));
        }
        else
        {
            l = '>';
            r = '<';
        }
        LCD_Ky_Tu(0, 0, l);
        LCD_Ky_Tu(0, 15, r);
        __delay_ms(15);
    }

    // ---- hang duoi : go tung chu ----
    for(i = 0; t2[i]; i++)
    {
        LCD_Ky_Tu(1, (unsigned char)(c2 + i), (unsigned char)t2[i]);
        __delay_ms(15);
    }

    // ---- giu ~0.44 giay, bieu tuong chuyen dong ----
    for(i = 0; i < 8; i++)
    {
        if(tu_dong)
        {
            l = (unsigned char)(1 + (i & 1));
            r = l;
            d1 = (i & 1) ? ' ' : '*';
            d2 = d1;
        }
        else
        {
            l = (i & 1) ? ' ' : '>';
            r = (i & 1) ? ' ' : '<';
            d1 = (i & 1) ? '=' : '#';
            d2 = d1;
        }
        LCD_Ky_Tu(0, 0, l);
        LCD_Ky_Tu(0, 15, r);
        LCD_Ky_Tu(1, 0, d1);                // trang tri 2 dau hang duoi
        LCD_Ky_Tu(1, 15, d2);
        __delay_ms(55);
    }

    LCD_Xoa();                              // xoa LCD + bo nho dem -> man hinh sach de ve lai
}

//==================================================
// BO DEM DONG LCD
//==================================================
void Xoa_Buf(void)
{
    unsigned char i;

    for(i = 0; i < 16; i++)
        buf[i] = ' ';
    buf[16] = 0;
}

void Dat_Chuoi(unsigned char vt, const char *s)
{
    while(*s && vt < 16)
    {
        buf[vt] = *s;
        vt++;
        s++;
    }
}

// ghi chuoi vao GIUA dong
void Dat_Giua(const char *s)
{
    unsigned char n = 0;

    while(s[n])
        n++;
    if(n > 16)
        n = 16;

    Dat_Chuoi((unsigned char)((16 - n) / 2), s);
}

// ghi so thap phan, can phai, do rong w (thua thi dien khoang trang)
void Dat_So(unsigned char vt, unsigned int v, unsigned char w)
{
    unsigned char i;

    for(i = w; i > 0; i--)
    {
        if(v > 0 || i == w)
            buf[vt + i - 1] = (char)('0' + (v % 10));
        else
            buf[vt + i - 1] = ' ';
        v = v / 10;
    }
}

// ghi so 2 chu so, co so 0 o dau (05, 12)
void Dat_2So(unsigned char vt, unsigned char v)
{
    buf[vt]     = (char)(v / 10 + '0');
    buf[vt + 1] = (char)(v % 10 + '0');
}

// ghi MM:SS (5 ky tu) tu tong so giay
void Dat_Gio(unsigned char vt, unsigned int tong)
{
    unsigned int p, s;

    p = tong / 60;
    s = tong % 60;

    buf[vt]     = (char)(p / 10 + '0');
    buf[vt + 1] = (char)(p % 10 + '0');
    buf[vt + 2] = ':';
    buf[vt + 3] = (char)(s / 10 + '0');
    buf[vt + 4] = (char)(s % 10 + '0');
}

// ghi gio thuc HH:MM (5 ky tu), dau ':' nhap nhay moi giay
void Dat_Dong_Ho(unsigned char vt)
{
    if(rtc_ok)
    {
        Dat_Gio(vt, (unsigned int)rtc_h * 60 + rtc_m);
        if(rtc_s & 1)
            buf[vt + 2] = ' ';
    }
    else
        Dat_Chuoi(vt, "--:--");
}

// ghi ngay thang nam DD/MM/20YY (10 ky tu)
void Dat_Ngay(unsigned char vt)
{
    if(rtc_ngay_ok)
    {
        Dat_2So(vt, rtc_d);
        buf[vt + 2] = '/';
        Dat_2So((unsigned char)(vt + 3), rtc_mo);
        buf[vt + 5] = '/';
        buf[vt + 6] = '2';
        buf[vt + 7] = '0';
        Dat_2So((unsigned char)(vt + 8), rtc_y);
    }
    else
        Dat_Chuoi(vt, "--/--/----");
}

// thanh muc: 'cells' o, moi o 5 muc (steps = 0 .. cells*5)
void Dat_Bar(unsigned char vt, unsigned char cells, unsigned char steps)
{
    unsigned char i;

    for(i = 0; i < cells; i++)
    {
        if(steps >= 5)
        {
            buf[vt + i] = (char)0xFF;       // o day
            steps -= 5;
        }
        else if(steps > 0)
        {
            buf[vt + i] = (char)(3 + steps);    // o day mot phan (ky tu tu tao 4..7)
            steps = 0;
        }
        else
            buf[vt + i] = ' ';
    }
}

// day 1 dong ra LCD - CHI ghi nhung ky tu thay doi (nhanh, khong nhap nhay)
void LCD_InDong(unsigned char dong)
{
    unsigned char i;
    unsigned char kt = 255;             // vi tri ke tiep neu ghi lien tuc

    for(i = 0; i < 16; i++)
    {
        if(buf[i] != dong_lcd[dong][i])
        {
            if(i != kt)
                LCD_Send((unsigned char)(0x80 | (dong ? 0x40 : 0x00) | i), 0);

            LCD_Send((unsigned char)buf[i], 1);
            dong_lcd[dong][i] = buf[i];
            kt = i + 1;
        }
    }
}

// 1 dong chu o GIUA, 2 dau la ky tu ic (' ' = khong co)
void Dong_Giua(unsigned char d, const char *s, char ic)
{
    Xoa_Buf();
    buf[0] = ic;
    buf[15] = ic;
    Dat_Giua(s);
    LCD_InDong(d);
}

//==================================================
// GIAO DIEN LCD
//==================================================

// so muc cua danh sach dang hien
unsigned char So_Muc(void)
{
    switch(man_hinh)
    {
        case MH_MENU:   return 4;           // CHE DO, TOC DO, HEN GIO, CAI DAT
        case MH_CHEDO:  return 2;           // AUTO, THU CONG
        case MH_THUCONG: return 3;          // QUAT, CB KC, CB ND
        case MH_CAIDAT: return 5;           // NG.QUAT, BAO ND, BAO KC, DONG HO, NGAY
        default:        return 0;
    }
}

// chi so dau cua danh sach dang hien trong bang TEN[]
unsigned char Co_So(void)
{
    switch(man_hinh)
    {
        case MH_MENU:  return 0;
        case MH_CHEDO: return 4;
        case MH_THUCONG: return 6;
        default:       return 9;            // MH_CAIDAT
    }
}

// ---------- man hinh chinh (cap nhat lien tuc) ----------
void Ve_Chinh(void)
{
    unsigned char t;

    // DONG 1: NGAY/THANG/NAM + GIO THUC
    Xoa_Buf();
    Dat_Ngay(0);
    Dat_Dong_Ho(11);
    LCD_InDong(0);

    // DONG 2: quat + duty + che do + nhiet do + (dem nguoc hen gio | khoang cach)
    Xoa_Buf();
    if(duty_hien_tai > 0)
    {
        spin += (duty_hien_tai > 60) ? 2 : 1;
        buf[0] = (char)(1 + ((spin >> 1) & 1));   // canh quat quay
    }
    else
        buf[0] = 1;

    Dat_So(1, duty_hien_tai, 3);
    buf[4] = '%';
    if(che_do == 0)
        buf[5] = 'A';                       // A = AUTO
    else
        buf[5] = quat_on ? 'O' : 'F';       // O = THU CONG quat ON, F = THU CONG quat OFF

    if(!nd_en)
        Dat_Chuoi(6, "---");                // cam bien nhiet do dang TAT
    else
    {
        if((nhiet_do >= nguong_bd_nhiet) && (bz_cnt & 1))
            buf[6] = '!';                   // canh bao nhiet do nhap nhay
        else
            buf[6] = 0;                     // nhiet ke

        if(dht_ok)
        {
            t = (nhiet_do > 99) ? 99 : nhiet_do;
            Dat_So(7, t, 2);
        }
        else
            Dat_Chuoi(7, "--");             // DHT11 khong doc duoc
        buf[9] = (char)0xDF;
    }

    if(co_hen_gio)                          // dem nguoc song song voi gio thuc
    {
        buf[10] = 3;                        // dong ho cat
        Dat_Gio(11, hen_gio);
    }
    else
    {
        if(khoang_cach >= 999)
            Dat_Chuoi(11, "---");           // khong do duoc / qua xa / cam bien tat
        else
            Dat_So(11, khoang_cach, 3);
        buf[14] = 'c';
        buf[15] = 'm';
    }

    LCD_InDong(1);
}

// ---------- danh sach doc, cuon tung muc, gio thuc + dem nguoc o goc phai ----------
void Ve_Danh_Sach(void)
{
    unsigned char n, r, idx, base, top, st;

    n = So_Muc();
    base = Co_So();
    top = ((unsigned char)(con_tro + 1) < n) ? con_tro : (unsigned char)(con_tro - 1);

    for(r = 0; r < 2; r++)
    {
        Xoa_Buf();
        idx = (unsigned char)(top + r);

        if(idx < n)
        {
            buf[0] = (con_tro == idx) ? '>' : ' ';
            Dat_Chuoi(1, TEN[base + idx]);
            if(man_hinh == MH_CHEDO && che_do == idx)
                buf[9] = '*';                   // che do dang chay

            if(man_hinh == MH_THUCONG)          // trang thai ON / OFF
            {
                st = (idx == 0) ? quat_on : ((idx == 1) ? cb_kc_on : cb_nd_on);
                Dat_Chuoi(7, st ? "ON" : "OFF");
            }
        }

        if(r == 0)
            Dat_Dong_Ho(11);                    // gio thuc
        else if(co_hen_gio)
        {
            buf[10] = 3;                        // dong ho cat
            Dat_Gio(11, hen_gio);               // dem nguoc hen gio
        }

        LCD_InDong(r);
    }
}

// ---------- nhap / chinh gia tri ----------
void Ve_Nhap(void)
{
    unsigned int mn, mx, v;
    unsigned char col;

    if(dich == HENGIO || dich == DONGHO)
    {
        Xoa_Buf();
        Dat_Chuoi(0, (dich == HENGIO) ? "HEN GIO" : "DONG HO");
        Dat_Gio(9, nhap_val);
        LCD_InDong(0);

        Xoa_Buf();                          // dau _ ngay duoi chu so dang chon
        col = (tg_pos < 2) ? tg_pos : (unsigned char)(tg_pos + 1);
        buf[9 + col] = '_';
        LCD_InDong(1);
        return;
    }

    if(dich == NGAYTHANG)
    {
        Xoa_Buf();
        Dat_Chuoi(0, "NGAY");
        Dat_2So(6, nhap_d);
        buf[8] = '/';
        Dat_2So(9, nhap_mo);
        buf[11] = '/';
        buf[12] = '2';
        buf[13] = '0';
        Dat_2So(14, nhap_y);
        LCD_InDong(0);

        Xoa_Buf();                          // dau __ ngay duoi truong dang chon
        if(tg_pos == 0)
        {
            buf[6] = '_';
            buf[7] = '_';
        }
        else if(tg_pos == 1)
        {
            buf[9] = '_';
            buf[10] = '_';
        }
        else
        {
            buf[14] = '_';
            buf[15] = '_';
        }
        LCD_InDong(1);
        return;
    }

    Xoa_Buf();
    Dat_Chuoi(0, TIEU_DE[dich]);
    LCD_InDong(0);

    Xoa_Buf();
    Dat_So(0, nhap_val, 3);

    if(dich == TOCDO)
        buf[3] = '%';
    else if(dich == KCACH)
        Dat_Chuoi(3, "cm");
    else                                    // NGQUAT, BDNHIET : do C
    {
        buf[3] = (char)0xDF;
        buf[4] = 'C';
    }

    mn = CF_MIN[dich];
    mx = CF_MAX[dich];
    v = nhap_val;
    if(v < mn) v = mn;
    if(v > mx) v = mx;
    Dat_Bar(6, 10, (unsigned char)(((v - mn) * 50) / (mx - mn)));
    LCD_InDong(1);
}

// ---------- man hinh nhap mat khau ----------
void Ve_MatKhau(void)
{
    unsigned char i;

    // dang bi khoa vi sai 3 lan
    if(mk_khoa > 0)
    {
        Dong_Giua(0, "SAI 3 LAN-KHOA", ' ');

        Xoa_Buf();
        Dat_Chuoi(3, "CHO ");
        Dat_So(7, mk_khoa, 2);
        Dat_Chuoi(10, "GIAY");
        LCD_InDong(1);
        return;
    }

    // vua nhap sai
    if(mk_loi > 0)
    {
        Dong_Giua(0, "SAI MAT KHAU!", ' ');

        Xoa_Buf();
        Dat_Chuoi(1, "CON ");
        buf[5] = (char)('0' + (3 - mk_sai));
        Dat_Chuoi(6, " LAN THU");
        LCD_InDong(1);
        return;
    }

    // binh thuong : so da nhan = '*', so dang chon hien thang, con lai = '_'
    Dong_Giua(0, "NHAP MAT KHAU", ' ');

    Xoa_Buf();
    buf[3]  = '[';
    buf[13] = ']';
    for(i = 0; i < 4; i++)
    {
        if(i < mk_len)
            buf[5 + i * 2] = '*';
        else if(i == mk_len)
            buf[5 + i * 2] = (char)('0' + mk_cur);
        else
            buf[5 + i * 2] = '_';
    }
    LCD_InDong(1);
}

// ---------- thong bao toan man hinh (tu tat khi het tb_cnt) ----------
void Ve_ThongBao(void)
{
    unsigned char ic;

    ic = (unsigned char)(1 + (tb_cnt & 1));     // canh quat nhap nhay

    switch(tb_loai)
    {
        case TB_VAY_BAT:
        case TB_VAY_TAT:
            Dong_Giua(0, "CAM UNG TAY:", (char)ic);
            Dong_Giua(1, (tb_loai == TB_VAY_BAT) ? "DA BAT QUAT" : "DA TAT QUAT", ' ');
            break;

        case TB_QUA_NGUONG:
        case TB_HET_NGUONG:
            Xoa_Buf();
            buf[0] = 0;                     // nhiet ke
            Dat_Chuoi(2, "NHIET DO");
            Dat_So(10, nhiet_do, 3);
            buf[13] = (char)0xDF;
            buf[14] = 'C';
            LCD_InDong(0);

            Xoa_Buf();
            Dat_Chuoi(0, (tb_loai == TB_QUA_NGUONG) ? "QUAT TU DONG BAT"
                                                    : "QUAT TU DONG TAT");
            LCD_InDong(1);
            break;

        case TB_HETGIO:
            Dong_Giua(0, "HET GIO HEN", (char)ic);
            Dong_Giua(1, "QUAT DA TAT", ' ');
            break;

        case TB_NGUOI_GAN:
            Dong_Giua(0, "CO NGUOI LAI GAN", ' ');

            Xoa_Buf();
            if(tb_cnt & 1)
            {
                buf[0] = '!';               // nhap nhay 2 dau
                buf[15] = '!';
            }
            Dat_Chuoi(1, "CACH BAN:");
            Dat_So(10, khoang_cach, 3);
            buf[13] = 'c';
            buf[14] = 'm';
            LCD_InDong(1);
            break;

        default:
            break;
    }
}

// ---------- dem nguoc 3-2-1 khi hen gio sap het ----------
void Ve_DemNguoc(void)
{
    unsigned char ic;

    ic = (unsigned char)(1 + (hen_gio & 1));

    Dong_Giua(0, "QUAT SAP TAT", (char)ic);

    Xoa_Buf();
    Dat_Chuoi(2, ">> ");
    buf[5] = (char)('0' + (unsigned char)hen_gio);
    Dat_Chuoi(6, " GIAY <<");
    LCD_InDong(1);
}

void LCD_Ve(void)
{
    // thong bao / dem nguoc de len tren moi man hinh (ke ca dang o menu),
    // tru luc dang nhap so / mat khau. Het thong bao -> tu ve lai man hinh truoc do.
    if(man_hinh != MH_NHAP && man_hinh != MH_MATKHAU)
    {
        if(co_hen_gio && hen_gio >= 1 && hen_gio <= 3)
        {
            Ve_DemNguoc();
            return;
        }

        if(tb_cnt > 0)
        {
            Ve_ThongBao();
            return;
        }
    }

    switch(man_hinh)
    {
        case MH_CHINH:   Ve_Chinh();      break;
        case MH_MENU:
        case MH_CHEDO:
        case MH_THUCONG:
        case MH_CAIDAT:  Ve_Danh_Sach();  break;
        case MH_NHAP:    Ve_Nhap();       break;
        case MH_MATKHAU: Ve_MatKhau();    break;
        default:         man_hinh = MH_CHINH; break;
    }
}
