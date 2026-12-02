/*
File:   main.h
Dung chung cho TOAN BO chuong trinh : khai bao chan, ma phim, hang so, bien dung chung (extern).
Cac bien nay duoc DINH NGHIA trong main.c.
*/

#ifndef main_h
#define main_h

#include <xc.h>

#define _XTAL_FREQ 20000000

//==================================================
// DINH NGHIA CHAN
//==================================================
#define BUZZ       RD1

#define LED_KC     RC0      // den bao khoang cach
#define LED_ND     RC3      // den bao nhiet do

#define DHT_PIN    RA0      // DHT11 DATA
#define DHT_TRIS   TRISA0

#define LCD_RS     RD7
#define LCD_RW     RD6
#define LCD_EN     RD5
#define LCD_D4     RD4
#define LCD_D5     RC7
#define LCD_D6     RC6
#define LCD_D7     RC5

#define TRIG       RD3
#define ECHO       RD2

// FC-51 cam ung tay (co vat can -> 0)
#define FC51       RB1

// 6 nut nhan (nhan = 0)
#define NUT1       RA1      // P1 -> LEN / TANG
#define NUT2       RA2      // P2 -> XUONG / GIAM
#define NUT3       RA3      // P3 -> TRANG CHU
#define NUT4       RA4      // P4 -> PHAI
#define NUT5       RA5      // P5 -> CHON
#define NUT6       RE0      // P6 -> MENU

//==================================================
// MA PHIM
//==================================================
#define K_LEN      'U'      // LEN / TANG
#define K_XUONG    'D'      // XUONG / GIAM
#define K_CHON     'S'      // CHON
#define K_PHAI     'R'      // PHAI
#define K_HOME     'H'      // TRANG CHU
#define K_MENU     'M'      // MENU

//==================================================
// HANG SO
//==================================================
// cac man hinh
#define MH_CHINH    0       // man hinh chinh (so lieu song)
#define MH_MENU     1       // menu chinh (4 muc)
#define MH_CHEDO    2       // chon che do : AUTO / THU CONG
#define MH_CAIDAT   3       // menu con CAI DAT (5 muc)
#define MH_NHAP     4       // nhap so / hen gio / gio / ngay
#define MH_MATKHAU  5       // nhap mat khau de vao CAI DAT
#define MH_THUCONG  6       // menu con THU CONG : QUAT / CB KC / CB ND (ON/OFF)

// cac gia tri dang nhap (TOCDO..KCACH cung la chi so trong cfg[])
#define TOCDO     1
#define HENGIO    2
#define NGQUAT    3
#define BDNHIET   4
#define KCACH     5
#define DONGHO    6         // dat gio DS1302 (khong nam trong cfg[])
#define NGAYTHANG 7         // dat ngay DS1302 (khong nam trong cfg[])

// cac loai thong bao tren LCD
#define TB_NONE        0
#define TB_VAY_BAT     1    // cam ung tay -> quat bat
#define TB_VAY_TAT     2    // cam ung tay -> quat tat
#define TB_QUA_NGUONG  3    // AUTO : nhiet vuot nguong -> quat bat
#define TB_HET_NGUONG  4    // AUTO : nhiet ha xuong    -> quat tat
#define TB_HETGIO      6    // het gio hen
#define TB_NGUOI_GAN   7    // co nguoi lai gan
#define TB_THOI_GIAN   20   // 20 x 100ms = 2 giay

// vua doi sang AUTO : khong hien thong bao QUAT TU DONG BAT/TAT trong thoi gian nay (100ms)
#define TB_IM_THOI_GIAN 30

// chu ky do cam bien (don vi 100ms)
#define T_DO_ND     30      // do nhiet do DHT11 moi 3 giay (DHT11 can >= 1 giay)
#define T_DO_KC     30      // do khoang cach moi 3 giay
#define T_DHT_LAI   14      // DHT11 doc loi -> thu lai sau 1.5 giay

// khoang cach hop le cua SR04 (cm), ngoai khoang nay hien "---"
#define KC_MIN      2
#define KC_MAX      250

// canh bao nguoi lai gan
#define T_KC_KEU    30      // buzzer keu + hien thong bao 3 giay (don vi 100ms)
#define KC_HYS      2       // phai ra xa hon nguong + KC_HYS (cm) moi tinh la het vi pham
                            // (chong do nhieu o sat nguong -> khong bao lap; dat 0 neu khong can)

// buzzer sai mat khau (don vi 100ms)
#define T_MK_KEU    12      // keu lien tuc 1.2 giay

// chong rung phim (don vi 1ms)
#define T_CHONGRUNG      12       // 12ms
#define T_LAP1     400      // giu LEN/XUONG 400ms moi bat dau lap
#define T_LAP      96       // lap moi 96ms

// cam ung tay: thoi gian nghi sau moi lan vay (ms)
#define T_VAY      800

// khoi dong quat : cap 100% trong KICK_START x 100ms de vuot ma sat (0 = tat chuc nang nay)
#define KICK_START 3

//==================================================
// BIEN TOAN CUC DUNG CHUNG (dinh nghia trong main.c)
//==================================================
extern unsigned char flag_100ms;
extern unsigned char co_ngat;          // FC-51 vua bao co tay (Timer2 phat hien)
extern unsigned char fc_dem;           // dem so lan lien tiep FC-51 = 0 (loc nhieu)
extern unsigned int  ms;               // tang moi 1ms (cho chong rung phim)
extern unsigned char T_cho;            // so giay da troi qua nhung main chua xu ly

// dong ho thoi gian thuc DS1302
extern unsigned char rtc_h, rtc_m, rtc_s;  // gio, phut, giay doc duoc
extern unsigned char rtc_d, rtc_mo, rtc_y; // ngay, thang, nam (00..99 = 2000..2099)
extern unsigned char rtc_ok;           // 1 = doc DS1302 duoc gio hop le (dang chay)
extern unsigned char rtc_ngay_ok;      // 1 = ngay thang nam doc duoc hop le
extern unsigned char rtc_bad;          // 1 = DS1302 dang dung (CH = 1) hoac o che do 12h
extern unsigned char rtc_s_cu;         // giay doc lan truoc (de phat hien giay moi)
extern unsigned char rtc_err;          // so lan doc lien tiep bi loai vi nhay bat thuong

extern unsigned int  dem_100;
extern unsigned char spin;             // pha quay canh quat

// cam bien
extern unsigned char nhiet_do;         // do C (0 neu DHT11 khong doc duoc / dang tat)
extern unsigned char dht_ok;           // 1 = DHT11 doc duoc
extern unsigned char dht_loi;          // so lan doc loi lien tiep
extern unsigned char dht_t;            // nhiet do vua doc
extern unsigned char dem_nd;           // dem nguoc den lan do nhiet do ke tiep (100ms)
extern unsigned char dem_kc;           // dem nguoc den lan do khoang cach ke tiep (100ms)
extern unsigned int  khoang_cach;      // cm ; 999 = khong do duoc / qua xa / dang tat

// dieu khien
extern unsigned char che_do;           // 0 = AUTO, 1 = THU CONG
extern unsigned char quat_on;          // THU CONG : 1 = quat chay (theo toc do tay), 0 = tat
extern unsigned char cb_kc_on;         // THU CONG : 1 = bat cam bien khoang cach
extern unsigned char cb_nd_on;         // THU CONG : 1 = bat cam bien nhiet do
extern unsigned char kc_en;            // cam bien khoang cach dang hoat dong that su (AUTO luon = 1)
extern unsigned char nd_en;            // cam bien nhiet do dang hoat dong that su (AUTO luon = 1)
extern unsigned char cfg[6];           // thong so cai dat, chi so TOCDO..KCACH
#define toc_do_tay       cfg[TOCDO]     // % toc do khi quat ON o THU CONG
#define nguong_quat      cfg[NGQUAT]    // do C bat quat (auto)
#define nguong_bd_nhiet  cfg[BDNHIET]   // do C : buzzer keu + LED nhiet do
#define nguong_kc        cfg[KCACH]     // cm : LED khoang cach + nguoi lai gan

extern unsigned char quat_tu_dong;     // AUTO : quat dang chay vi nong
extern unsigned char auto_ep;          // AUTO : 0 = theo nhiet do, 1 = cam ung tay ep BAT, 2 = ep TAT
extern unsigned char tb_im;            // dem nguoc (100ms) : > 0 thi khong hien TB QUAT TU DONG BAT/TAT
extern unsigned char duty_hien_tai;    // toc do dat (%), dung de hien thi / dieu khien
extern unsigned char duty_pwm;         // duty thuc te dang xuat ra PWM
extern unsigned char quat_kick;        // dem so lan 100ms cap 100% de khoi dong quat
extern unsigned char bz_cnt;
extern unsigned char bz_hen;           // buzzer het gio hen (ngat quang)
extern unsigned char bz_kc;            // buzzer nguoi lai gan (ngat quang)
extern unsigned char bz_mk;            // buzzer sai mat khau (lien tuc)
extern unsigned char kc_vp;            // 1 = dang o trong vung vi pham khoang cach (da bao roi)

// cam ung tay
extern unsigned int t_vay;             // moc thoi gian lan vay truoc

// hen gio
extern unsigned int  hen_gio;          // so giay con lai
extern unsigned char co_hen_gio;

// thong bao tren LCD
extern unsigned char tb_loai;
extern unsigned char tb_cnt;           // dem nguoc (don vi 100ms), 0 = khong hien

// mat khau
extern unsigned char mk_buf[4];
extern unsigned char mk_len;           // so ky tu da nhan
extern unsigned char mk_cur;           // con so dang chon (0..9) o vi tri ke tiep
extern unsigned char mk_sai;           // so lan sai lien tiep
extern unsigned char mk_khoa;          // so giay con bi khoa
extern unsigned char mk_loi;           // hien "SAI MAT KHAU" (don vi 100ms)

// giao dien
extern unsigned char man_hinh;
extern unsigned char man_cha;          // man hinh quay lai sau khi nhap
extern unsigned char con_tro;          // muc dang chon trong danh sach
extern unsigned char dich;             // dang nhap gia tri nao
extern unsigned int  nhap_val;         // gia tri nhap (hen gio: tong so giay ; dong ho: tong so phut)
extern unsigned char nhap_d, nhap_mo, nhap_y;  // gia tri nhap khi dat ngay
extern unsigned char tg_pos;           // vi tri dang chon (gio: 0..3 ; ngay: 0..2)
extern unsigned char can_ve;
extern unsigned char hu_cm;            // hieu ung doi che do dang cho chay: 0 = khong, 1 = vao AUTO, 2 = vao MANUAL

#endif /* MAIN_H */
