/*
File:   newmain.c
Author: ASUS

HE THONG QUAT TU DONG - PIC16F877A - THACH ANH 20MHz

*** SO DO CHAN (theo so do PCB) ***
LCD16x2 4 bit : RS = RD7, RW = RD6, E = RD5
                D4 = RD4, D5 = RC7, D6 = RC6, D7 = RC5
DHT11 : DATA = RA0  (BAT BUOC co dien tro keo len 4.7k..10k noi DATA -> 5V)
SR04  : TRIG = RD3, ECHO = RD2
BUZZER : RD1
LED KHOANG CACH (D6) : RC0   (sang khi vat can gan hon nguong, het vi pham thi tat)
LED NHIET DO    (D7) : RC3   (sang khi nhiet do >= nguong bao dong)
Cau H L298 : IN1 = RC2, IN2 = RD0, ENA = ENB = RC1 (PWM / CCP2)
DS1302 : 3 day IO / SCLK / RST noi vao RB2, RB4, RB5 (chuong trinh TU DO chan nao la chan nao)
         VCC2 = 5V, VCC1 = pin 3V (KHONG dung pin 9V), thach anh 32.768kHz o X1, X2
         NEN them dien tro 10k keo xuong GND o chan RST
FC-51 (cam ung tay) : OUT = RB1 (co vat can -> OUT = 0), doc bang Timer2 moi 1ms (RB1 khong co ngat)
6 NUT NHAN (moi nut 1 chan, nhan = muc 0, co tro keo len 10k):
   P1 = RA1   P2 = RA2   P3 = RA3   P4 = RA4   P5 = RA5   P6 = RE0

*** BIEN DICH: MPLAB X -> Project Properties -> XC8 Compiler -> Optimization level >= 1 (hoac s)
    Khong dung -O0 vi se tran bo nho chuong trinh cua PIC16F877A ***

KHOI DONG :
   - Hieu ung "INSTALLING" kieu cong nghe : quet khoi, cac giai doan cai dat, thanh tien trinh
     1% -> 100%, xong keu 2 tieng bip. Che do mac dinh khi khoi dong = AUTO (khong thong bao).

DS1302 (CHAY THAT TREN PCB) :
   - Chuong trinh KHONG BAO GIO tu ghi gio. Khi bat nguon chi DOC gio tu DS1302 va hien thi.
   - Cai gio / ngay : MENU -> CAI DAT (mat khau 1234) -> DONG HO / NGAY. Gia tri ghi thang vao
     DS1302, pin 3V giu cho DS1302 chay tiep ke ca khi tat nguon chinh.
   - Neu DS1302 moi hoac het pin (dong ho dung) thi LCD hien --:--, vao menu cai gio mot lan.

CHE DO QUAT :
   - AUTO     : quat chay theo nhiet do, cam ung tay (FC-51) bat/tat quat,
                DHT11 va SR04 luon hoat dong
   - THU CONG : QUAT ON/OFF, DHT11 / FC-51 KHONG tac dong den quat
        + FC-51 CHI hoat dong o AUTO
        + CB ND tat : nhiet do hien "---", khong do, khong keu coi / sang LED nhiet
          CB ND bat : van hien nhiet do va canh bao, nhung KHONG anh huong toc do quat
        + CB KC tat : khoang cach hien "---", khong do, khong keu coi / sang LED khoang cach
        + coi van keu theo cac nguyen nhan khac (hen gio, sai mat khau, cam bien con bat)
   - Toc do (LEN/XUONG o man hinh chinh, menu TOC DO) chi tac dong khi quat chay o THU CONG
   - PWM : toc do dat >= 70% giu nguyen ; < 70% thi PWM thuc = toc do / 10
           (60% -> 6%, 50% -> 5%, ... 10% -> 1%)

DOI CHE DO :
   - Nut PHAI (P4) o man hinh chinh : AUTO -> ON -> OFF -> AUTO
        (ON / OFF = THU CONG, quat bat / tat)
   - MENU -> CHE DO : 2 muc AUTO / THU CONG ; chon THU CONG se vao menu con :
        QUAT ON/OFF, CB KC ON/OFF (cam bien khoang cach), CB ND ON/OFF (cam bien nhiet do)
   - Hieu ung "SYSTEM MODE / AUTO MODE ON" hoac "SYSTEM MODE / MANUAL MODE ON" (~1 giay,
     tieng Anh, co ky hieu trang tri) CHI hien khi VAO hoac RA khoi che do AUTO
     (AUTO -> THU CONG, THU CONG -> AUTO). Xong hieu ung man hinh duoc ve lai NGAY (khong bi trang).
     KHONG co hieu ung khi : ON <-> OFF, bat/tat quat hay cam bien trong menu THU CONG,
     doi toc do, het gio hen, cac phim khac. Dang o AUTO chon lai AUTO cung khong co hieu ung.
   - Vua doi sang AUTO thi khong hien them thong bao "QUAT TU DONG BAT/TAT" trong ~3 giay.

DO CAC CAM BIEN :
   - Nhiet do (DHT11) va khoang cach (SR04) : moi 3 giay do 1 lan
   - Khoang cach : do 3 lan lay gia tri giua, ngoai 2..250cm hien "---"
   - Doc DHT11 loi 3 lan lien tiep -> hien "--", quat AUTO va bao dong nhiet tam ngung

CANH BAO :
   - NGUOI LAI GAN : CHI bao 1 LAN luc BAT DAU vi pham (khoang cach < nguong BAO KC) :
     LCD hien "CO NGUOI LAI GAN" + khoang cach, buzzer keu 3 giay.
     Van o trong vung vi pham thi KHONG bao lai. Chi khi ra khoi vung (>= nguong + KC_HYS cm)
     roi lai vi pham thi moi bao tiep.
   - LED RC0 : sang suot thoi gian vi pham, het vi pham thi tat
   - NHIET DO : nhiet do >= nguong BAO ND -> buzzer keu ngat quang + LED RC3
   - HEN GIO : het gio hen -> buzzer keu 3 giay, quat tat (sang THU CONG, OFF)
   - SAI MAT KHAU : buzzer keu lien tuc 1.2 giay cung luc hien "SAI MAT KHAU!"

6 NUT NHAN :
   P1 = LEN / TANG
   P2 = XUONG / GIAM
   P3 = TRANG CHU  (ve man hinh chinh tu bat ky dau)
   P4 = PHAI       (doi che do o trang chu / sang vi tri ke tiep khi nhap / xoa 1 so khi nhap mat khau)
   P5 = CHON       (vao muc / OK luu)
   P6 = MENU       (mo menu chinh tu bat ky dau)

MENU : CHE DO / TOC DO / HEN GIO / CAI DAT (mat khau 1234)
       (khong con muc xem cam bien : nhiet do, khoang cach xem ngay o man hinh chinh)
       CAI DAT : NG.QUAT, BAO ND, BAO KC, DONG HO, NGAY

HIEN THI: ky tu tu tao (CGRAM): 0=nhiet ke 1,2=canh quat quay 3=dong ho cat
          4..7 + 0xFF = thanh muc (progress bar)
          Man hinh chinh dong 2, chu cai thu 5 : A = AUTO, O = THU CONG quat ON, F = THU CONG quat OFF
*/

#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = OFF
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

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
// BANG HANG (nam trong flash, khong ton RAM)
//==================================================
// gioi han / buoc / mac dinh cua cac thong so (chi so = TOCDO..KCACH)
// TOC DO toi thieu 10% de che do ON luon co quat chay
const unsigned char CF_MIN[6]  = {0,  10, 0, 10, 20,   5};
const unsigned char CF_MAX[6]  = {0, 100, 0, 50, 50, 100};
const unsigned char CF_BUOC[6] = {0,  10, 0,  1,  1,   5};
const unsigned char CF_MD[6]   = {0, 100, 0, 30, 35,  20};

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

// buoc tang/giam hen gio theo vi tri: 10 phut, 1 phut, 10 giay, 1 giay
const unsigned int buoc_gio[4] = {600, 60, 10, 1};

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

const unsigned char MAT_KHAU[4] = {'1', '2', '3', '4'};   // doi tuy y

//==================================================
// BIEN TOAN CUC
//==================================================
unsigned char flag_100ms;
unsigned char co_ngat;          // FC-51 vua bao co tay (Timer2 phat hien)
unsigned char fc_dem;           // dem so lan lien tiep FC-51 = 0 (loc nhieu)
unsigned int  ms;               // tang moi 1ms (cho chong rung phim)
unsigned char T_cho;            // so giay da troi qua nhung main chua xu ly

// dong ho thoi gian thuc DS1302
unsigned char rtc_h, rtc_m, rtc_s;  // gio, phut, giay doc duoc
unsigned char rtc_d, rtc_mo, rtc_y; // ngay, thang, nam (00..99 = 2000..2099)
unsigned char rtc_ok;           // 1 = doc DS1302 duoc gio hop le (dang chay)
unsigned char rtc_ngay_ok;      // 1 = ngay thang nam doc duoc hop le
unsigned char rtc_bad;          // 1 = DS1302 dang dung (CH = 1) hoac o che do 12h
unsigned char rtc_s_cu;         // giay doc lan truoc (de phat hien giay moi)
unsigned char rtc_err;          // so lan doc lien tiep bi loai vi nhay bat thuong

unsigned int  dem_100;
unsigned char spin;             // pha quay canh quat

// cam bien
unsigned char nhiet_do;         // do C (0 neu DHT11 khong doc duoc / dang tat)
unsigned char dht_ok;           // 1 = DHT11 doc duoc
unsigned char dht_loi;          // so lan doc loi lien tiep
unsigned char dht_t;            // nhiet do vua doc
unsigned char dem_nd;           // dem nguoc den lan do nhiet do ke tiep (100ms)
unsigned char dem_kc;           // dem nguoc den lan do khoang cach ke tiep (100ms)
unsigned int  khoang_cach;      // cm ; 999 = khong do duoc / qua xa / dang tat

// dieu khien
unsigned char che_do;           // 0 = AUTO, 1 = THU CONG
unsigned char quat_on;          // THU CONG : 1 = quat chay (theo toc do tay), 0 = tat
unsigned char cb_kc_on;         // THU CONG : 1 = bat cam bien khoang cach
unsigned char cb_nd_on;         // THU CONG : 1 = bat cam bien nhiet do
unsigned char kc_en;            // cam bien khoang cach dang hoat dong that su (AUTO luon = 1)
unsigned char nd_en;            // cam bien nhiet do dang hoat dong that su (AUTO luon = 1)
unsigned char cfg[6];           // thong so cai dat, chi so TOCDO..KCACH
#define toc_do_tay       cfg[TOCDO]     // % toc do khi quat ON o THU CONG
#define nguong_quat      cfg[NGQUAT]    // do C bat quat (auto)
#define nguong_bd_nhiet  cfg[BDNHIET]   // do C : buzzer keu + LED nhiet do
#define nguong_kc        cfg[KCACH]     // cm : LED khoang cach + nguoi lai gan

unsigned char quat_tu_dong;     // AUTO : quat dang chay vi nong
unsigned char auto_ep;          // AUTO : 0 = theo nhiet do, 1 = cam ung tay ep BAT, 2 = ep TAT
unsigned char tb_im;            // dem nguoc (100ms) : > 0 thi khong hien TB QUAT TU DONG BAT/TAT
unsigned char duty_hien_tai;    // toc do dat (%), dung de hien thi / dieu khien
unsigned char duty_pwm;         // duty thuc te dang xuat ra PWM
unsigned char quat_kick;        // dem so lan 100ms cap 100% de khoi dong quat
unsigned char bz_cnt;
unsigned char bz_hen;           // buzzer het gio hen (ngat quang)
unsigned char bz_kc;            // buzzer nguoi lai gan (ngat quang)
unsigned char bz_mk;            // buzzer sai mat khau (lien tuc)
unsigned char kc_vp;            // 1 = dang o trong vung vi pham khoang cach (da bao roi)

// cam ung tay
unsigned int t_vay;             // moc thoi gian lan vay truoc

// hen gio
unsigned int  hen_gio;          // so giay con lai
unsigned char co_hen_gio;

// thong bao tren LCD
unsigned char tb_loai;
unsigned char tb_cnt;           // dem nguoc (don vi 100ms), 0 = khong hien

// mat khau
unsigned char mk_buf[4];
unsigned char mk_len;           // so ky tu da nhan
unsigned char mk_cur;           // con so dang chon (0..9) o vi tri ke tiep
unsigned char mk_sai;           // so lan sai lien tiep
unsigned char mk_khoa;          // so giay con bi khoa
unsigned char mk_loi;           // hien "SAI MAT KHAU" (don vi 100ms)

// giao dien
unsigned char man_hinh;
unsigned char man_cha;          // man hinh quay lai sau khi nhap
unsigned char con_tro;          // muc dang chon trong danh sach
unsigned char dich;             // dang nhap gia tri nao
unsigned int  nhap_val;         // gia tri nhap (hen gio: tong so giay ; dong ho: tong so phut)
unsigned char nhap_d, nhap_mo, nhap_y;  // gia tri nhap khi dat ngay
unsigned char tg_pos;           // vi tri dang chon (gio: 0..3 ; ngay: 0..2)
unsigned char can_ve;
unsigned char hu_cm;            // hieu ung doi che do dang cho chay: 0 = khong, 1 = vao AUTO, 2 = vao MANUAL

char buf[17];                   // bo dem 1 dong LCD
char dong_lcd[2][16];           // noi dung LCD dang hien (chi ghi o thay doi)

void Dieu_Khien_Quat(void);     // khai bao truoc

//==================================================
// BAO THONG BAO LEN LCD (chi goi tu chuong trinh chinh, khong goi trong ngat)
//==================================================
void Bao(unsigned char loai)
{
    tb_loai = loai;
    tb_cnt  = TB_THOI_GIAN;
    can_ve  = 1;
}

// dong bo bat/tat cam bien theo che do
//   AUTO     : ca 2 cam bien luon hoat dong
//   THU CONG : theo cb_nd_on / cb_kc_on do nguoi dung chon
// Cam bien TAT -> gia tri hien "---", cac canh bao phu thuoc cam bien do cung ngung
// (coi van keu theo cac nguyen nhan khac)
void Cam_Bien_Dong_Bo(void)
{
    unsigned char nd, kc;

    nd = (che_do == 0 || cb_nd_on) ? 1 : 0;
    kc = (che_do == 0 || cb_kc_on) ? 1 : 0;

    if(nd != nd_en)
    {
        nd_en = nd;
        if(nd)
            dem_nd = 0;                     // vua bat -> do ngay o lan 100ms ke tiep
        else
        {
            nhiet_do = 0;                   // tat -> khong canh bao nhiet, hien "---"
            dht_ok = 0;
            dht_loi = 0;
        }
    }

    if(kc != kc_en)
    {
        kc_en = kc;
        if(kc)
            dem_kc = 3;                     // vua bat -> do sau ~0.3s (le voi nhiet do, tranh do 2 cam bien cung 1 nhip)
        else
        {
            khoang_cach = 999;              // tat -> hien "---"
            kc_vp = 0;                      // het vi pham : LED tat
            bz_kc = 0;                      // dung coi khoang cach
            if(tb_cnt > 0 && tb_loai == TB_NGUOI_GAN)
                tb_cnt = 0;                 // tat luon thong bao nguoi lai gan
        }
    }
}

// dat che do quat va ap dung NGAY (KHONG co hieu ung)
//   m = 0 : AUTO
//   m = 1 : THU CONG ; q = trang thai quat : 0 tat, 1 bat, 2 giu nguyen trang thai dang co
void Dat_Che_Do(unsigned char m, unsigned char q)
{
    if(m == 1)
    {
        if(q == 2)
            quat_on = (che_do == 0) ? ((duty_hien_tai > 0) ? 1 : 0) : quat_on;
        else
            quat_on = q;

        if(toc_do_tay < 10)
            toc_do_tay = 100;
    }
    else
    {
        auto_ep = 0;                        // vao AUTO : bo lenh cam ung tay cu
        tb_im = TB_IM_THOI_GIAN;            // khong hien them TB QUAT TU DONG BAT/TAT
    }

    che_do = m;
    Cam_Bien_Dong_Bo();
    Dieu_Khien_Quat();
    can_ve = 1;
}

//==================================================
// NGAT : TIMER2 (1ms) dem thoi gian
//        doc FC-51 (RB1) moi 1ms, co vat can 5ms lien tiep -> co_ngat
// Timer2 : prescaler 1:4, PR2 = 249, postscaler 1:5
//   -> 250 x 4 x 5 = 5000 chu ky = 1ms
//==================================================
void __interrupt() NGAT(void)
{
    if(TMR2IF)
    {
        TMR2IF = 0;

        ms++;

        // FC-51 : tay che cam bien (OUT = 0) -> bao 1 lan khi du 5ms lien tiep
        if(FC51 == 0)
        {
            if(fc_dem < 5)
            {
                fc_dem++;
                if(fc_dem == 5)
                    co_ngat = 1;
            }
        }
        else
            fc_dem = 0;

        dem_100++;
        if(dem_100 >= 100)              // 100 x 1ms = 100ms
        {
            dem_100 = 0;
            flag_100ms = 1;
        }
    }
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

// doi che do do NGUOI DUNG chon.
// Hieu ung CHI hien khi VAO hoac RA khoi AUTO (AUTO <-> THU CONG).
// ON <-> OFF (cung la THU CONG), chon lai che do dang chay : KHONG co hieu ung.
//   m = 0 : AUTO ; m = 1 : THU CONG ; q = trang thai quat khi vao THU CONG (0 tat, 1 bat, 2 giu nguyen)
void Chuyen_Che_Do(unsigned char m, unsigned char q)
{
    unsigned char cu_auto, moi_auto;

    if(m == che_do && q == 2)               // chon lai che do dang chay -> khong lam gi
        return;

    cu_auto = (che_do == 0) ? 1 : 0;
    moi_auto = (m == 0) ? 1 : 0;

    Dat_Che_Do(m, q);

    // KHONG chay hieu ung o day (dang nam sau nhieu tang goi ham -> tran ngan xep 8 muc cua PIC16).
    // Chi danh dau, vong lap chinh (main) se chay hieu ung o tang goi nong.
    if(cu_auto != moi_auto)
        hu_cm = moi_auto ? 1 : 2;           // 1 = vao AUTO, 2 = vao MANUAL

    can_ve = 1;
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
// DS1302 : giao tiep 3 day IO / SCLK / RST, gui bit thap truoc
// 3 day noi vao RB2, RB4, RB5. Chan nao la IO, SCLK, RST duoc TU DO luc khoi dong
// Thanh ghi : 0x80 giay (bit7 = CH, 1 = dung), 0x82 phut, 0x84 gio (bit7 = 1 : 12h),
//             0x86 ngay, 0x88 thang, 0x8A thu, 0x8C nam,
//             0x8E bao ve ghi (WP, bit7 = 1 : cam ghi)
//             0xC4 / 0xC5 : RAM byte 2 (ghi / doc) - dung de thu chan, khong dung toi gio
// Lenh doc = lenh ghi | 1 ; che do burst : 0xBF (doc)
//==================================================
#define DS_MASK_ALL  0x34                   // RB2 | RB4 | RB5

unsigned char ds_io, ds_clk, ds_rst;        // mat na bit trong PORTB cua 3 chan (dat trong RTC_Init)

// 6 cach noi {IO, SCLK, RST}. Dong dau = du doan theo so do : IO = RB2, SCLK = RB5, RST = RB4
const unsigned char DS_PERM[6][3] =
{
    {0x04, 0x20, 0x10},
    {0x04, 0x10, 0x20},
    {0x10, 0x20, 0x04},
    {0x10, 0x04, 0x20},
    {0x20, 0x10, 0x04},
    {0x20, 0x04, 0x10}
};

void DS_Dat(unsigned char m, unsigned char v)
{
    if(v)
        PORTB |= m;
    else
        PORTB &= (unsigned char)~m;
}

void DS_Bat_Dau(unsigned char lenh)
{
    unsigned char i;

    TRISB &= (unsigned char)~DS_MASK_ALL;   // ca 3 chan la ngo ra
    DS_Dat(ds_clk, 0);
    DS_Dat(ds_rst, 1);
    __delay_us(4);

    for(i = 0; i < 8; i++)                  // gui byte lenh, bit thap truoc
    {
        DS_Dat(ds_io, lenh & 0x01);
        __delay_us(2);
        DS_Dat(ds_clk, 1);
        __delay_us(2);
        DS_Dat(ds_clk, 0);
        __delay_us(2);
        lenh >>= 1;
    }
}

void DS_Ket_Thuc(void)
{
    DS_Dat(ds_rst, 0);
    DS_Dat(ds_clk, 0);
    TRISB &= (unsigned char)~DS_MASK_ALL;   // IO tro lai ngo ra
    DS_Dat(ds_io, 0);
    __delay_us(4);
}

void DS_Ghi_Byte(unsigned char d)
{
    unsigned char i;

    TRISB &= (unsigned char)~ds_io;         // IO la ngo ra
    for(i = 0; i < 8; i++)
    {
        DS_Dat(ds_io, d & 0x01);
        __delay_us(2);
        DS_Dat(ds_clk, 1);
        __delay_us(2);
        DS_Dat(ds_clk, 0);
        __delay_us(2);
        d >>= 1;
    }
}

// doc 1 byte (goi sau DS_Bat_Dau voi lenh doc)
unsigned char DS_Doc_Byte(void)
{
    unsigned char i, d = 0;

    TRISB |= ds_io;                         // IO la ngo vao
    __delay_us(2);                          // cho chan on dinh
    for(i = 0; i < 8; i++)
    {
        if(PORTB & ds_io)                   // bit hien tai
            d |= (unsigned char)(1 << i);
        DS_Dat(ds_clk, 1);
        __delay_us(2);
        DS_Dat(ds_clk, 0);
        __delay_us(2);
    }
    return d;
}

// ghi 1 thanh ghi (reg = 0x80, 0x82, 0x84, 0x86, 0x88, 0x8A, 0x8C, 0x8E, 0xC4)
void DS_Ghi(unsigned char reg, unsigned char d)
{
    DS_Bat_Dau(reg);
    DS_Ghi_Byte(d);
    DS_Ket_Thuc();
}

// doc 1 byte RAM (lenh doc : 0xC5 = RAM byte 2)
unsigned char DS_Doc_Ram(unsigned char lenh_doc)
{
    unsigned char v;

    DS_Bat_Dau(lenh_doc);
    v = DS_Doc_Byte();
    DS_Ket_Thuc();
    return v;
}

unsigned char Bcd2Bin(unsigned char b)
{
    return (unsigned char)((b >> 4) * 10 + (b & 0x0F));
}

unsigned char Bin2Bcd(unsigned char v)
{
    return (unsigned char)(((v / 10) << 4) | (v % 10));
}

// doc gio:phut:giay + ngay/thang/nam (burst : giay, phut, gio, ngay, thang, thu, nam)
void RTC_Doc(void)
{
    unsigned char s, m, h, d, mo, y;

    DS_Bat_Dau(0xBF);
    s  = DS_Doc_Byte();
    m  = DS_Doc_Byte();
    h  = DS_Doc_Byte();
    d  = DS_Doc_Byte();
    mo = DS_Doc_Byte();
    y  = DS_Doc_Byte();                     // thu trong tuan (bo qua)
    y  = DS_Doc_Byte();                     // nam
    DS_Ket_Thuc();

    rtc_bad = ((s & 0x80) || (h & 0x80)) ? 1 : 0;       // CH = 1 (dong ho dung) hoac che do 12h
    rtc_s = Bcd2Bin(s & 0x7F);
    rtc_m = Bcd2Bin(m & 0x7F);
    rtc_h = Bcd2Bin(h & 0x3F);
    rtc_d = Bcd2Bin(d & 0x3F);
    rtc_mo = Bcd2Bin(mo & 0x1F);
    rtc_y = Bcd2Bin(y);

    // chi tin khi dong ho dang chay va gia tri hop le
    rtc_ok = (!rtc_bad && rtc_s <= 59 && rtc_m <= 59 && rtc_h <= 23) ? 1 : 0;
    rtc_ngay_ok = (rtc_ok && rtc_d >= 1 && rtc_d <= 31 &&
                   rtc_mo >= 1 && rtc_mo <= 12 && rtc_y <= 99) ? 1 : 0;
}

// dat gio:phut (giay = 0, CH = 0 -> dong ho chay, che do 24h) - CHI goi tu menu DONG HO
void RTC_Ghi(unsigned char h, unsigned char m)
{
    DS_Ghi(0x8E, 0x00);                     // cho phep ghi (WP = 0)
    DS_Ghi(0x84, Bin2Bcd(h));               // gio, bit7 = 0 : 24h
    DS_Ghi(0x82, Bin2Bcd(m));               // phut
    DS_Ghi(0x80, 0x00);                     // giay = 0, CH = 0 -> chay
}

// dat ngay/thang/nam (nam 00..99 = 2000..2099) - CHI goi tu menu NGAY
void RTC_Ghi_Ngay(unsigned char d, unsigned char mo, unsigned char y)
{
    DS_Ghi(0x8E, 0x00);                     // cho phep ghi (WP = 0)
    DS_Ghi(0x86, Bin2Bcd(d));
    DS_Ghi(0x88, Bin2Bcd(mo));
    DS_Ghi(0x8C, Bin2Bcd(y));
}

void RTC_Dat_Chan(unsigned char p)
{
    ds_io  = DS_PERM[p][0];
    ds_clk = DS_PERM[p][1];
    ds_rst = DS_PERM[p][2];
}

// thu cach noi bang RAM (KHONG dung toi gio): ghi 2 mau, doc lai dung ca 2 -> dung chan
unsigned char DS_Thu_Chan(void)
{
    unsigned char a, b;

    DS_Ghi(0x8E, 0x00);                     // WP = 0 (chi bo bao ve ghi)
    DS_Ghi(0xC4, 0xA5);
    a = DS_Doc_Ram(0xC5);
    DS_Ghi(0xC4, 0x5A);
    b = DS_Doc_Ram(0xC5);
    return (a == 0xA5 && b == 0x5A) ? 1 : 0;
}

// Khoi dong DS1302 : CHI DOC, khong bao gio ghi gio
//   B1 : doc thu tren 6 cach noi, DS1302 dang chay nho pin se tra ve gio hop le
//   B2 : khong doc duoc gio (chip moi / dong ho dung) -> tim chan bang RAM thu
//   Neu chua co gio hop le -> hien --:--, vao CAI DAT -> DONG HO / NGAY de cai
void RTC_Init(void)
{
    unsigned char lan, p, found;

    RTC_Dat_Chan(0);
    TRISB &= (unsigned char)~DS_MASK_ALL;
    PORTB &= (unsigned char)~DS_MASK_ALL;

    found = 0;
    for(lan = 0; lan < 3 && !found; lan++)
    {
        if(lan)
            __delay_ms(20);

        for(p = 0; p < 6; p++)
        {
            RTC_Dat_Chan(p);
            RTC_Doc();
            if(rtc_ok)
            {
                found = 1;
                break;
            }
        }
    }

    if(!found)                              // chua co gio -> chi tim chan, KHONG ghi gio
    {
        for(p = 0; p < 6; p++)
        {
            RTC_Dat_Chan(p);
            if(DS_Thu_Chan())
            {
                found = 1;
                break;
            }
        }
        if(!found)
            RTC_Dat_Chan(0);
        RTC_Doc();
    }

    rtc_s_cu = rtc_s;
}

// goi moi 100ms : doc DS1302, moi lan giay thay doi thi cong them vao T_cho
// Loc nhieu : trong 100ms giay chi duoc tang 0..3 va gio:phut chi duoc tang 0..1 phut,
// doc ra gia tri nhay bat thuong thi bo qua, giu gia tri cu (tranh nhay gio / mat giay hen gio)
void RTC_Cap_Nhat(void)
{
    unsigned char ok_cu, ngay_cu, diff;
    unsigned char s0, m0, h0, d0, mo0, y0;
    unsigned int t_cu, t_moi, dm;

    ok_cu = rtc_ok;
    ngay_cu = rtc_ngay_ok;
    s0 = rtc_s;
    m0 = rtc_m;
    h0 = rtc_h;
    d0 = rtc_d;
    mo0 = rtc_mo;
    y0 = rtc_y;
    t_cu = (unsigned int)h0 * 60 + m0;

    RTC_Doc();

    if(!rtc_ok)
        return;

    if(ok_cu)
    {
        diff = (unsigned char)(rtc_s + 60 - s0);
        if(diff >= 60)
            diff -= 60;

        t_moi = (unsigned int)rtc_h * 60 + rtc_m;
        dm = (t_moi + 1440 - t_cu) % 1440;

        if(diff > 3 || dm > 1)              // nhay bat thuong -> bo qua
        {
            rtc_s = s0;
            rtc_m = m0;
            rtc_h = h0;
            rtc_d = d0;
            rtc_mo = mo0;
            rtc_y = y0;
            rtc_ngay_ok = ngay_cu;

            rtc_err++;
            if(rtc_err >= 5)                // lech keo dai -> lay gio moi lam moc (khong cong giay)
            {
                rtc_err = 0;
                RTC_Doc();
                rtc_s_cu = rtc_s;
            }
            return;
        }
        rtc_err = 0;

        // ngay chi duoc doi khi qua nua dem (gio:phut quay ve nho hon)
        if(ngay_cu && t_moi >= t_cu &&
           (rtc_d != d0 || rtc_mo != mo0 || rtc_y != y0))
        {
            rtc_d = d0;
            rtc_mo = mo0;
            rtc_y = y0;
        }

        if(diff > 0)
        {
            if((unsigned int)T_cho + diff > 250)
                T_cho = 250;
            else
                T_cho += diff;
        }
    }

    rtc_s_cu = rtc_s;
}

//==================================================
// DHT11 : DATA = RA0 (1 day), can dien tro keo len ngoai
// Host keo thap >= 18ms -> tha day -> DHT keo thap 80us, cao 80us
// -> 40 bit (5 byte): do am nguyen, do am le, nhiet do nguyen, nhiet do le, checksum
// Moi bit : thap ~50us roi cao 26us (bit 0) hoac 70us (bit 1) -> lay mau sau 40us
// Tat ngat luc doc (~5ms) de Timer2 khong lam sai thoi gian bit
//==================================================

// cho chan DHT11 dat muc 'muc' (0/1), toi da ~180us ; tra ve 0 neu qua thoi gian
unsigned char DHT_Cho(unsigned char muc)
{
    unsigned char t = 0;

    while((DHT_PIN ? 1 : 0) != muc)
    {
        __delay_us(2);
        t++;
        if(t >= 60)
            return 0;
    }
    return 1;
}

// doc DHT11 : tra ve 1 neu thanh cong (nhiet do nam trong dht_t)
unsigned char DHT_Doc(void)
{
    unsigned char b[5], i, j, d, ok;

    DHT_PIN = 0;                    // chot muc 0
    DHT_TRIS = 0;                   // keo thap >= 18ms
    __delay_ms(20);

    do { GIE = 0; } while(GIE);     // tat ngat trong luc doc bit
    DHT_TRIS = 1;                   // tha day (dien tro keo len dua len muc cao)

    ok = 0;
    if(DHT_Cho(0) && DHT_Cho(1) && DHT_Cho(0))      // DHT tra loi : thap 80us, cao 80us
    {
        ok = 1;
        for(i = 0; i < 5 && ok; i++)
        {
            d = 0;
            for(j = 0; j < 8; j++)
            {
                if(!DHT_Cho(1))                     // het 50us thap
                {
                    ok = 0;
                    break;
                }
                __delay_us(40);                     // lay mau : van cao -> bit 1
                d <<= 1;
                if(DHT_PIN)
                    d |= 1;
                if(!DHT_Cho(0))                     // het xung cao
                {
                    ok = 0;
                    break;
                }
            }
            b[i] = d;
        }
    }

    GIE = 1;

    if(ok && (unsigned char)(b[0] + b[1] + b[2] + b[3]) == b[4])
    {
        dht_t = b[2];
        return 1;
    }

    return 0;
}

// do nhiet do 1 lan va dat thoi diem do ke tiep
void Do_Nhiet_Do(void)
{
    if(DHT_Doc())
    {
        nhiet_do = dht_t;
        dht_ok = 1;
        dht_loi = 0;
        dem_nd = T_DO_ND - 1;
    }
    else
    {
        if(dht_loi < 250)
            dht_loi++;
        if(dht_loi >= 3)                    // loi lien tiep -> coi nhu khong co cam bien
        {
            dht_ok = 0;
            nhiet_do = 0;
        }
        dem_nd = T_DHT_LAI;                 // thu lai som hon
    }
}

//==================================================
// 6 NUT NHAN (moi nut 1 chan, nhan = 0)
//==================================================
unsigned char Quet_Phim(void)
{
    if(NUT1 == 0) return K_LEN;
    if(NUT2 == 0) return K_XUONG;
    if(NUT3 == 0) return K_HOME;
    if(NUT4 == 0) return K_PHAI;
    if(NUT5 == 0) return K_CHON;
    if(NUT6 == 0) return K_MENU;

    return 0;
}

// DOC PHIM CO CHONG RUNG (may trang thai, KHONG chan chuong trinh)
//  0 : cho nhan
//  1 : thay phim -> phai on dinh T_CHONGRUNG moi tinh la 1 lan nhan
//  2 : dang giu (LEN, XUONG tu lap)
//  3 : vua nha -> phai nha on dinh T_CHONGRUNG moi cho nhan tiep
unsigned char Doc_Phim()
{
    static unsigned char st = 0;
    static unsigned char k_cur = 0;
    static unsigned int t0 = 0;
    static unsigned char lap = 0;
    static unsigned int t_scan = 0;
    unsigned char k;
    unsigned int now;

    now = ms;
    if((unsigned int)(now - t_scan) < 4)    // quet phim moi 4ms
        return 0;
    t_scan = now;

    k = Quet_Phim();

    switch(st)
    {
        case 0:
            if(k)
            {
                k_cur = k;
                t0 = now;
                st = 1;
            }
            break;

        case 1:
            if(k != k_cur)
            {
                if(k)
                {
                    k_cur = k;              // doi phim -> do lai
                    t0 = now;
                }
                else
                    st = 0;                 // nhieu ngan -> bo
            }
            else if((unsigned int)(now - t0) >= T_CHONGRUNG)
            {
                st = 2;
                t0 = now;
                lap = 0;
                return k_cur;               // xac nhan nhan phim
            }
            break;

        case 2:
            if(k == 0)
            {
                t0 = now;
                st = 3;
            }
            else if(k == k_cur && (k == K_LEN || k == K_XUONG))
            {
                if(lap == 0)
                {
                    if((unsigned int)(now - t0) >= T_LAP1)
                    {
                        lap = 1;
                        t0 = now;
                        return k_cur;
                    }
                }
                else if((unsigned int)(now - t0) >= T_LAP)
                {
                    t0 = now;
                    return k_cur;
                }
            }
            break;

        case 3:
            if(k)
                st = 2;                     // rung: van dang giu
            else if((unsigned int)(now - t0) >= T_CHONGRUNG)
                st = 0;
            break;

        default:
            st = 0;
            break;
    }

    return 0;
}

//==================================================
// PWM QUAT : RC1 / CCP2 -> ENA + ENB cua L298
// Timer2 prescaler 1:4, PR2 = 249 -> PWM 5kHz, do phan giai 0..1000
// Chieu quay co dinh : IN1 (RC2) = 1, IN2 (RD0) = 0
// duty = 0   : tat han module CCP2, RC1 = 0 (EN = 0 -> dong co dung han, khong bi xung rac)
// duty = 100 : CCPR2L = 250 > PR2 -> chan luon o muc cao
//==================================================
void PWM_Init(void)
{
    TRISC1 = 0;
    RC1 = 0;
    PR2 = 249;
    CCP2CON = 0x00;                         // PWM tat cho den khi can chay
    CCPR2L = 0;
    T2CON = 0x25;                           // TMR2 ON, prescaler 1:4, postscaler 1:5 -> ngat 1ms
}

void PWM_Set_Duty(unsigned char duty)
{
    unsigned int v;

    if(duty == 0)
    {
        CCP2CON = 0x00;                     // tat PWM
        RC1 = 0;                            // EN = 0
        return;
    }

    if(duty > 100)
        duty = 100;

    v = (unsigned int)duty * 10;            // 1..1000

    CCPR2L = (unsigned char)(v >> 2);
    CCP2CON = (unsigned char)(0x0C | ((v & 0x03) << 4));   // PWM mode + 2 bit thap cua duty
}

// doi toc do dat (%) -> duty PWM thuc te
//   0          -> 0
//   70..100    -> giu nguyen
//   10..60     -> chia 10 (60 -> 6, 50 -> 5, ... 10 -> 1), toi thieu 1
unsigned char PWM_Map(unsigned char d)
{
    if(d == 0)
        return 0;
    if(d >= 70)
        return (d > 100) ? 100 : d;

    d = (unsigned char)(d / 10);
    if(d == 0)
        d = 1;
    return d;
}

//==================================================
// SIEU AM HC-SR04 : ECHO = RD2, TRIG = RD3
// Timer1 prescaler 1:4 -> 0.8us / xung ; cm = xung / 72
// Do 3 lan, lay gia tri giua (loc nhieu). Ngoai KC_MIN..KC_MAX -> 999 (hien "---")
//==================================================
unsigned int Do_1_Lan(void)
{
    unsigned int t;

    TMR1ON = 0;
    TMR1H = 0;
    TMR1L = 0;

    TRIG = 1;
    __delay_us(12);
    TRIG = 0;

    TMR1ON = 1;
    while(ECHO == 0)
    {
        if(TMR1H >= 0x10)                   // 3.3ms khong thay echo
        {
            TMR1ON = 0;
            return 999;
        }
    }

    TMR1ON = 0;
    TMR1H = 0;
    TMR1L = 0;
    TMR1ON = 1;

    while(ECHO == 1)
    {
        if(TMR1H >= 0x47)                   // ~14.5ms ~ 250cm : qua xa
        {
            TMR1ON = 0;
            return 999;
        }
    }

    TMR1ON = 0;

    t = ((unsigned int)TMR1H << 8) | TMR1L;
    t = t / 72;

    if(t < KC_MIN || t > KC_MAX)            // ngoai tam do tin cay -> khong hop le
        return 999;

    return t;
}

unsigned int Do_Khoang_Cach(void)
{
    unsigned int a0, a1, a2, tmp;

    a0 = Do_1_Lan();
    __delay_ms(25);
    a1 = Do_1_Lan();
    __delay_ms(25);
    a2 = Do_1_Lan();

    // sap xep 3 gia tri tang dan, lay gia tri giua (999 = khong hop le nam o cuoi)
    if(a0 > a1) { tmp = a0; a0 = a1; a1 = tmp; }
    if(a1 > a2) { tmp = a1; a1 = a2; a2 = tmp; }
    if(a0 > a1) { tmp = a0; a0 = a1; a1 = tmp; }

    return a1;                              // >= 2 gia tri hop le moi co so; con lai = 999 -> "---"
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

//==================================================
// XU LY PHIM
//==================================================

// so ngay toi da cua thang mo, nam y (00..99 = 2000..2099, nam nhuan khi y chia het cho 4)
unsigned char Ngay_Max(unsigned char mo, unsigned char y)
{
    if(mo == 2)
        return (y & 3) ? 28 : 29;
    if(mo == 4 || mo == 6 || mo == 9 || mo == 11)
        return 30;
    return 31;
}

// tang / giam gia tri dang nhap
//   tang = 1 : tang, 0 : giam
//   nho  = 1 : buoc 1 don vi (PHAI), 0 : buoc theo bang (LEN/XUONG)
void Dieu_Chinh(unsigned char tang, unsigned char nho)
{
    unsigned int mn, mx, bc, lim;
    unsigned char n;

    if(dich == NGAYTHANG)
    {
        if(tg_pos == 0)                     // ngay
        {
            n = Ngay_Max(nhap_mo, nhap_y);
            if(tang)
            {
                nhap_d++;
                if(nhap_d > n) nhap_d = 1;
            }
            else
            {
                if(nhap_d <= 1) nhap_d = n;
                else nhap_d--;
            }
        }
        else if(tg_pos == 1)                // thang
        {
            if(tang)
            {
                nhap_mo++;
                if(nhap_mo > 12) nhap_mo = 1;
            }
            else
            {
                if(nhap_mo <= 1) nhap_mo = 12;
                else nhap_mo--;
            }
        }
        else                                // nam
        {
            if(tang)
            {
                nhap_y++;
                if(nhap_y > 99) nhap_y = 0;
            }
            else
            {
                if(nhap_y == 0) nhap_y = 99;
                else nhap_y--;
            }
        }

        n = Ngay_Max(nhap_mo, nhap_y);      // doi thang/nam -> cat ngay cho hop le
        if(nhap_d > n)
            nhap_d = n;
        return;
    }

    if(dich == HENGIO || dich == DONGHO)
    {
        bc = buoc_gio[tg_pos];
        lim = (dich == HENGIO) ? 6000 : 1440;   // 99:59 (giay) hoac 24:00 (phut)

        if(tang)
        {
            nhap_val += bc;
            if(nhap_val >= lim)
                nhap_val -= lim;            // quay ve 00:xx
        }
        else
        {
            if(nhap_val >= bc)
                nhap_val -= bc;
            else
                nhap_val = nhap_val + lim - bc;
        }
    }
    else
    {
        mn = CF_MIN[dich];
        mx = CF_MAX[dich];
        bc = nho ? 1 : CF_BUOC[dich];

        if(nhap_val > mx) nhap_val = mx;
        if(nhap_val < mn) nhap_val = mn;

        if(tang)
        {
            nhap_val += bc;
            if(nhap_val > mx) nhap_val = mx;
        }
        else
        {
            if(nhap_val >= mn + bc) nhap_val -= bc;
            else nhap_val = mn;
        }
    }
}

// vao man hinh nhap so
void Vao_Nhap(unsigned char d, unsigned char cha)
{
    dich = d;
    man_cha = cha;
    tg_pos = 0;

    if(d == HENGIO)
        nhap_val = co_hen_gio ? hen_gio : 0;
    else if(d == DONGHO)                    // nhap_val = tong so phut trong ngay (HH:MM)
        nhap_val = rtc_ok ? ((unsigned int)rtc_h * 60 + rtc_m) : 0;
    else if(d == NGAYTHANG)
    {
        if(rtc_ngay_ok)
        {
            nhap_d = rtc_d;
            nhap_mo = rtc_mo;
            nhap_y = rtc_y;
        }
        else                                // chua co ngay -> bat dau tu 01/01/2026
        {
            nhap_d = 1;
            nhap_mo = 1;
            nhap_y = 26;
        }
    }
    else
        nhap_val = cfg[d];

    man_hinh = MH_NHAP;
}

// luu gia tri vua nhap
void Ap_Dung(void)
{
    unsigned char n;

    if(dich == HENGIO)                          // 00:00 = huy
    {
        if(nhap_val > 5999) nhap_val = 5999;

        if(nhap_val == 0)
        {
            co_hen_gio = 0;
            hen_gio = 0;
        }
        else
        {
            if(!co_hen_gio || nhap_val != hen_gio)
            {
                // bat dau dem moi : bo cac giay chua xu ly
                T_cho = 0;
            }
            hen_gio = nhap_val;
            co_hen_gio = 1;
        }
    }
    else if(dich == DONGHO)                     // ghi gio moi vao DS1302
    {
        if(nhap_val > 1439) nhap_val = 1439;
        RTC_Ghi((unsigned char)(nhap_val / 60), (unsigned char)(nhap_val % 60));
        RTC_Doc();                              // doc lai, bo qua "giay moi" do vua dat
        rtc_s_cu = rtc_s;
        rtc_err = 0;
    }
    else if(dich == NGAYTHANG)                  // ghi ngay moi vao DS1302
    {
        n = Ngay_Max(nhap_mo, nhap_y);
        if(nhap_d > n)
            nhap_d = n;
        RTC_Ghi_Ngay(nhap_d, nhap_mo, nhap_y);
        RTC_Doc();
        rtc_s_cu = rtc_s;
        rtc_err = 0;
    }
    else                                        // TOCDO, NGQUAT, BDNHIET, KCACH
    {
        if(nhap_val < CF_MIN[dich]) nhap_val = CF_MIN[dich];
        if(nhap_val > CF_MAX[dich]) nhap_val = CF_MAX[dich];
        cfg[dich] = (unsigned char)nhap_val;

        if(dich == TOCDO)
            Dieu_Khien_Quat();                  // ap dung ngay neu quat dang chay theo toc do tay
    }
}

// chon muc idx trong danh sach dang hien (idx = con_tro)
void Chon_Muc(unsigned char idx)
{
    switch(man_hinh)
    {
        case MH_MENU:
            switch(idx)
            {
                case 0:                                     // CHE DO
                    man_hinh = MH_CHEDO;
                    con_tro = che_do;
                    break;
                case 1: Vao_Nhap(TOCDO, MH_MENU);  break;   // TOC DO
                case 2: Vao_Nhap(HENGIO, MH_MENU); break;   // HEN GIO
                case 3:                                     // CAI DAT : hoi mat khau
                    man_hinh = MH_MATKHAU;
                    mk_len = 0;
                    mk_cur = 0;
                    mk_loi = 0;
                    break;
                default: break;
            }
            break;

        case MH_CHEDO:                              // AUTO / THU CONG
            Chuyen_Che_Do(idx, 2);                  // hieu ung CHI khi AUTO <-> THU CONG
            if(idx == 1)                            // THU CONG -> vao menu bat/tat quat, cam bien
            {
                man_hinh = MH_THUCONG;
                con_tro = 0;
            }
            break;

        case MH_THUCONG:                            // CHON = dao ON / OFF (khong co hieu ung)
            if(idx == 0)
                quat_on = quat_on ? 0 : 1;
            else if(idx == 1)
                cb_kc_on = cb_kc_on ? 0 : 1;
            else
                cb_nd_on = cb_nd_on ? 0 : 1;
            Cam_Bien_Dong_Bo();
            Dieu_Khien_Quat();
            break;

        case MH_CAIDAT:
            if(idx <= 2)                            // NG.QUAT, BAO ND, BAO KC
                Vao_Nhap((unsigned char)(NGQUAT + idx), MH_CAIDAT);
            else if(idx == 3)
                Vao_Nhap(DONGHO, MH_CAIDAT);
            else
                Vao_Nhap(NGAYTHANG, MH_CAIDAT);
            break;

        default:
            break;
    }
}

// kiem tra mat khau (du 4 so)
void Kiem_Tra_MK(void)
{
    unsigned char i, dung;

    dung = (mk_len == 4);
    for(i = 0; i < 4 && dung; i++)
    {
        if(mk_buf[i] != MAT_KHAU[i])
            dung = 0;
    }

    mk_len = 0;
    mk_cur = 0;

    if(dung)                                // dung -> vao CAI DAT
    {
        mk_sai = 0;
        mk_loi = 0;
        man_hinh = MH_CAIDAT;
        con_tro = 0;
    }
    else                                    // sai
    {
        bz_mk = T_MK_KEU;                   // buzzer keu 1.2 giay cung luc hien SAI MAT KHAU

        mk_sai++;
        if(mk_sai >= 3)                     // sai 3 lan -> khoa 30 giay
        {
            mk_sai = 0;
            mk_loi = 0;
            mk_khoa = 30;
        }
        else
        {
            mk_loi = 15;                    // hien "SAI MAT KHAU" 1.5 giay
        }
    }
}

void Xu_Ly_Phim(unsigned char k)
{
    unsigned char n;

    // TRANG CHU : ve man hinh chinh tu bat ky dau (dang nhap thi bo qua, khong luu)
    if(k == K_HOME)
    {
        man_hinh = MH_CHINH;
        mk_len = 0;
        mk_cur = 0;
        mk_loi = 0;
        can_ve = 1;
        return;
    }

    // MENU : mo menu chinh tu bat ky dau (dang nhap thi bo qua, khong luu)
    if(k == K_MENU)
    {
        man_hinh = MH_MENU;
        con_tro = 0;
        mk_len = 0;
        mk_cur = 0;
        mk_loi = 0;
        can_ve = 1;
        return;
    }

    switch(man_hinh)
    {
        //-------------------------------------------
        case MH_CHINH:
            if(k == K_LEN && che_do == 1)           // THU CONG : tang toc do 10%
            {
                if(toc_do_tay >= 90) toc_do_tay = 100;
                else toc_do_tay += 10;
                Dieu_Khien_Quat();
            }
            else if(k == K_XUONG && che_do == 1)    // THU CONG : giam toc do 10% (toi thieu 10%)
            {
                if(toc_do_tay >= 20) toc_do_tay -= 10;
                else toc_do_tay = 10;
                Dieu_Khien_Quat();
            }
            else if(k == K_PHAI)                    // AUTO -> ON -> OFF -> AUTO
            {
                if(che_do == 0)
                    Chuyen_Che_Do(1, 1);            // AUTO -> THU CONG, quat ON  (CO hieu ung)
                else if(quat_on)
                    Chuyen_Che_Do(1, 0);            // ON -> OFF, van THU CONG    (KHONG hieu ung)
                else
                    Chuyen_Che_Do(0, 2);            // OFF -> AUTO                (CO hieu ung)
            }
            break;

        //-------------------------------------------
        case MH_MENU:
        case MH_CHEDO:
        case MH_THUCONG:
        case MH_CAIDAT:
            n = So_Muc();

            if(k == K_XUONG)                        // muc ke tiep (cuon xuong)
            {
                con_tro++;
                if(con_tro >= n) con_tro = 0;
            }
            else if(k == K_LEN)                     // muc truoc (cuon len)
            {
                if(con_tro == 0) con_tro = n - 1;
                else con_tro--;
            }
            else if(k == K_CHON)                    // xac nhan
            {
                Chon_Muc(con_tro);
            }
            break;

        //-------------------------------------------
        case MH_MATKHAU:
            if(mk_khoa == 0)                        // dang khoa thi bo qua cac phim
            {
                if(k == K_LEN)                      // doi con so dang chon
                {
                    if(mk_cur >= 9) mk_cur = 0;
                    else mk_cur++;
                    mk_loi = 0;
                }
                else if(k == K_XUONG)
                {
                    if(mk_cur == 0) mk_cur = 9;
                    else mk_cur--;
                    mk_loi = 0;
                }
                else if(k == K_CHON)                // nhan so, du 4 so -> kiem tra
                {
                    if(mk_len < 4)
                    {
                        mk_buf[mk_len] = (unsigned char)('0' + mk_cur);
                        mk_len++;
                        mk_cur = 0;
                        mk_loi = 0;
                    }

                    if(mk_len == 4)
                        Kiem_Tra_MK();
                }
                else if(k == K_PHAI)                // xoa 1 so
                {
                    if(mk_len > 0)
                    {
                        mk_len--;
                        mk_cur = (unsigned char)(mk_buf[mk_len] - '0');
                    }
                }
            }
            break;

        //-------------------------------------------
        case MH_NHAP:
            if(k == K_CHON)                         // OK : luu
            {
                Ap_Dung();
                if(dich == HENGIO)                  // cai hen gio xong -> ve man hinh chinh xem dem nguoc
                    man_hinh = MH_CHINH;
                else
                    man_hinh = man_cha;
            }
            else if(k == K_LEN)
            {
                Dieu_Chinh(1, 0);
            }
            else if(k == K_XUONG)
            {
                Dieu_Chinh(0, 0);
            }
            else if(k == K_PHAI)
            {
                if(dich == HENGIO || dich == DONGHO)    // sang vi tri ke tiep (quay vong)
                {
                    if(tg_pos >= 3) tg_pos = 0;
                    else tg_pos++;
                }
                else if(dich == NGAYTHANG)              // ngay -> thang -> nam
                {
                    if(tg_pos >= 2) tg_pos = 0;
                    else tg_pos++;
                }
                else                                    // tang 1 don vi
                    Dieu_Chinh(1, 1);
            }
            break;

        default:
            man_hinh = MH_CHINH;
            break;
    }

    can_ve = 1;
}

//==================================================
// DIEU KHIEN QUAT (che do AUTO / THU CONG)
//   THU CONG : quat ON -> chay toc do tay, OFF -> tat ; cam bien KHONG tac dong den quat
//   AUTO : quat chay theo nhiet do ; cam ung tay (auto_ep) bat/tat quat,
//          lenh cam ung tay tu huy khi nhiet do vuot / ha qua nguong
// duty_hien_tai = toc do DAT (hien thi), duty_pwm = duty thuc te xuat ra PWM
//==================================================
void Dieu_Khien_Quat(void)
{
    unsigned char duty = 0, out, cu;
    int d;

    if(che_do == 1)                                         // THU CONG
    {
        duty = quat_on ? toc_do_tay : 0;
        quat_tu_dong = 0;
        auto_ep = 0;
    }
    else                                                    // AUTO theo nhiet do
    {
        cu = quat_tu_dong;

        if(nhiet_do >= nguong_quat)
        {
            if(!quat_tu_dong)
            {
                quat_tu_dong = 1;
                if(tb_im == 0)                              // vua doi sang AUTO thi khong bao them
                    Bao(TB_QUA_NGUONG);
            }
        }
        else if((int)nhiet_do < (int)nguong_quat - 1)
        {
            if(quat_tu_dong)
            {
                quat_tu_dong = 0;
                if(tb_im == 0)
                    Bao(TB_HET_NGUONG);
            }
        }

        if(quat_tu_dong != cu)                              // nhiet do doi trang thai -> huy lenh cam ung tay
            auto_ep = 0;

        if(auto_ep == 2)                                    // cam ung tay ep TAT
            duty = 0;
        else if(quat_tu_dong)
        {
            // 40% tai nguong, +6% moi do, toi da 100%
            d = 40 + ((int)nhiet_do - (int)nguong_quat) * 6;
            if(d < 40)  d = 40;
            if(d > 100) d = 100;
            duty = (unsigned char)d;
        }
        else if(auto_ep == 1)                               // cam ung tay ep BAT
            duty = toc_do_tay;
    }

    // khoi dong quat : tu dung -> chay voi duty thap thi dong co khong du luc de quay,
    // cap 100% khoang 300ms de vuot ma sat roi ha ve toc do dat
    if(duty == 0)
        quat_kick = 0;
    else if(duty_hien_tai == 0 && duty < 70)
        quat_kick = KICK_START;

    duty_hien_tai = duty;

    out = PWM_Map(duty);                                    // doi sang duty PWM thuc te
    if(quat_kick > 0)
    {
        quat_kick--;
        out = 100;
    }

    if(out != duty_pwm)
    {
        duty_pwm = out;
        PWM_Set_Duty(out);
    }
}

//==================================================
// CAM UNG TAY (CHI O CHE DO AUTO) : dao trang thai quat
//   quat dang chay -> TAT (ep tat den khi nhiet do doi trang thai hoac vay lai)
//   quat dang tat  -> BAT (ep bat den khi nhiet do doi trang thai hoac vay lai)
// Che do THU CONG : cam ung tay khong co tac dung
//==================================================
void Doi_Quat(void)
{
    if(che_do != 0)
        return;

    if(duty_hien_tai > 0)
    {
        auto_ep = 2;
        Bao(TB_VAY_TAT);
    }
    else
    {
        auto_ep = 1;
        if(toc_do_tay < 10)
            toc_do_tay = 100;
        Bao(TB_VAY_BAT);
    }

    Dieu_Khien_Quat();                      // ap dung ngay, khong cho 100ms
}

//==================================================
// NGUOI LAI GAN : goi ngay sau moi lan do khoang cach
//   - Khi BAT DAU vi pham (khoang cach < nguong BAO KC, truoc do chua vi pham) :
//       hien thong bao + buzzer 3 giay, danh dau kc_vp = 1
//   - Con dang vi pham (kc_vp = 1) : KHONG bao lai
//   - Ra khoi vung (>= nguong + KC_HYS, hoac khong do duoc) : kc_vp = 0, lan vi pham sau se bao lai
//==================================================
void Xet_Nguoi_Gan(void)
{
    if(khoang_cach < nguong_kc)
    {
        if(!kc_vp)
        {
            kc_vp = 1;
            bz_kc = T_KC_KEU;               // buzzer keu 3 giay
            Bao(TB_NGUOI_GAN);
            tb_cnt = T_KC_KEU;              // thong bao hien dung trong luc buzzer keu
        }
    }
    else if(khoang_cach >= (unsigned int)nguong_kc + KC_HYS)
    {
        kc_vp = 0;                          // gom ca truong hop khong do duoc (999)
    }
}

//==================================================
// BUZZER : keu ngat quang (200ms keu / 300ms nghi)
//   - nhiet do >= nguong bao dong (keu lien tuc theo nhiet) - chi khi cam bien nhiet dang bat
//   - het gio hen (bz_hen), nguoi lai gan (bz_kc) : keu ngat quang theo so lan 100ms
//   - sai mat khau (bz_mk) : keu lien tuc
//==================================================
void Canh_Bao(void)
{
    unsigned char cb = 0;

    if(nd_en && nhiet_do >= nguong_bd_nhiet)
        cb = 1;

    if(bz_hen > 0)                  // het gio hen -> keu
    {
        bz_hen--;
        cb = 1;
    }

    if(bz_kc > 0)                   // co nguoi lai gan -> keu
    {
        bz_kc--;
        cb = 1;
    }

    bz_cnt++;
    if(bz_cnt >= 5)
        bz_cnt = 0;

    if(bz_mk > 0)                   // sai mat khau -> keu lien tuc
    {
        bz_mk--;
        BUZZ = 1;
    }
    else
        BUZZ = (cb && bz_cnt < 2) ? 1 : 0;
}

//==================================================
// DEN BAO : LED_ND (RC3) sang khi nhiet do >= nguong bao dong (cam bien nhiet dang bat)
//           LED_KC (RC0) sang suot thoi gian vi pham khoang cach (kc_vp), het vi pham thi tat
//==================================================
void Den_Canh_Bao(void)
{
    LED_ND = (nd_en && nhiet_do >= nguong_bd_nhiet) ? 1 : 0;
    LED_KC = kc_vp ? 1 : 0;
}

//==================================================
// TAC VU MOI GIAY (T_cho tang moi khi DS1302 sang giay moi)
//==================================================
void Tick_1s(void)
{
    // dem lui thoi gian khoa mat khau
    if(mk_khoa > 0)
    {
        mk_khoa--;
        if(man_hinh == MH_MATKHAU)
            can_ve = 1;
    }

    if(co_hen_gio)
    {
        if(hen_gio > 0)
            hen_gio--;

        if(hen_gio == 0)
        {
            co_hen_gio = 0;
            Dat_Che_Do(1, 0);       // het gio : sang THU CONG, quat OFF (KHONG hieu ung, da co thong bao HET GIO)
            bz_hen = 30;            // buzzer keu 3 giay
            Bao(TB_HETGIO);
        }
        else if(hen_gio <= 3)       // 3,2,1 : dem nguoc tren LCD + bip moi giay
        {
            bz_hen = 3;
            can_ve = 1;
        }
    }
}

//==================================================
// CHUONG TRINH CHINH
//==================================================
void main(void)
{
    unsigned char k, i;

    OPTION_REG = 0x05;      // bat pull-up RB (Timer0 khong dung)
    ADCON1 = 0x06;          // tat ca chan la digital (RA0 = DHT11, khong con dung ADC)
    ADCON0 = 0x00;          // tat ADC

    TRISA = 0x3F;           // RA0 (DHT11, tu doi chieu khi doc), RA1-RA5 (nut P1-P5) vao
    TRISB = 0x03;           // RB1 (FC-51), RB0 (khong dung) vao ; RB2, RB4, RB5 (DS1302) ra
    TRISC = 0x00;           // RC0 (LED KC), RC1 (PWM), RC2 (IN1), RC3 (LED ND), RC5-RC7 (LCD) ra
    TRISD = 0x04;           // RD2 (ECHO) vao ; cac chan con lai ra
    TRISE = 0x01;           // RE0 (nut P6) vao

    PORTA = 0;              // RA0 = 0 : khi keo xuong de goi DHT11 chi can doi TRISA0
    PORTB = 0;              // 3 chan DS1302 keo thap ngay tu dau (RST = 0)
    PORTC = 0x04;           // IN1 (RC2) = 1, cac chan con lai = 0 (2 LED tat)
    PORTD = 0;              // IN2 (RD0) = 0, buzzer tat
    PORTE = 0;

    T1CON = 0x20;           // Timer1 prescaler 1:4 (dung do sieu am), chua chay

    // ---- gia tri khoi tao ----
    for(i = 0; i < 6; i++)
        cfg[i] = CF_MD[i];  // toc do 100%, nguong quat 30, bao dong nhiet 35, bao khoang cach 20
    khoang_cach = 999;
    che_do = 0;             // MAC DINH KHI KHOI DONG = AUTO (khong thong bao doi che do)
    quat_on = 0;
    cb_kc_on = 1;           // mac dinh khi vao THU CONG : 2 cam bien dang bat
    cb_nd_on = 1;
    kc_en = 1;              // AUTO : 2 cam bien hoat dong
    nd_en = 1;
    kc_vp = 0;
    tb_im = 0;
    man_hinh = MH_MENU;
    man_cha = MH_CHINH;
    can_ve = 1;

    PWM_Init();             // cung bat Timer2
    LCD_Init();

    TMR2IF = 0;
    TMR2IE = 1;             // ngat Timer2 1ms
    PEIE = 1;
    GIE = 1;

    // ---- man hinh khoi dong INSTALLING (~4 giay, cung la thoi gian cho DHT11 on dinh) ----
    Hieu_Ung_Khoi_Dong();

    RTC_Init();             // DS1302 : CHI DOC gio dang chay, KHONG BAO GIO tu ghi gio

    // ---- do cam bien lan dau, dieu khien ngay ----
    Do_Nhiet_Do();          // DHT11 loi -> thu lai sau 1.5 giay
    khoang_cach = Do_Khoang_Cach();
    dem_kc = T_DO_KC / 2;   // le 1.5 giay so voi do nhiet do, 2 lan do khong dung cung 1 nhip
    Dieu_Khien_Quat();

    flag_100ms = 0;
    T_cho = 0;
    co_ngat = 0;
    tb_cnt = 0;             // khong hien thong bao luc vua khoi dong
    t_vay = ms;

    Xet_Nguoi_Gan();        // dang co nguoi o gan luc bat nguon -> bao luon 1 lan
    Den_Canh_Bao();

    man_hinh = MH_CHINH;    // khoi dong vao MAN HINH CHINH
    con_tro = 0;
    can_ve = 1;

    while(1)
    {
        // ---- phim ----
        k = Doc_Phim();
        if(k)
        {
            // dang co thong bao tren man hinh -> bam phim chi de tat thong bao
            if(tb_cnt > 0 && man_hinh != MH_NHAP && man_hinh != MH_MATKHAU)
            {
                tb_cnt = 0;
                can_ve = 1;
            }
            else
                Xu_Ly_Phim(k);
        }

        // ---- hieu ung doi che do : chay o day (tang goi nong nhat) de khong tran ngan xep ----
        if(hu_cm)
        {
            Hieu_Ung_Che_Do(hu_cm == 1);    // xong la LCD da xoa sach + bo nho dem dong bo
            hu_cm = 0;
            flag_100ms = 0;
            co_ngat = 0;                    // bo cam ung tay xay ra trong luc chay hieu ung
            t_vay = ms;
            can_ve = 1;
            LCD_Ve();                       // ve lai man hinh ngay, khong bi trang
        }

        // ---- FC-51 (RB1, Timer2 phat hien) : cam ung tay CHI co tac dung o che do AUTO ----
        if(co_ngat)
        {
            co_ngat = 0;
            if(che_do == 0 && (unsigned int)(ms - t_vay) >= T_VAY)    // chong nhan doi
            {
                t_vay = ms;
                Doi_Quat();
            }
        }

        // ---- moi 100ms : do, dieu khien, cap nhat LCD song ----
        if(flag_100ms)
        {
            flag_100ms = 0;

            if(tb_im > 0)
                tb_im--;

            // nhiet do DHT11 : moi T_DO_ND x 100ms (mac dinh 3 giay), chi khi cam bien dang bat
            if(nd_en)
            {
                if(dem_nd > 0)
                    dem_nd--;
                else
                    Do_Nhiet_Do();
            }

            // khoang cach : moi T_DO_KC x 100ms (mac dinh 3 giay), chi khi cam bien dang bat
            if(kc_en)
            {
                if(dem_kc > 0)
                    dem_kc--;
                else
                {
                    dem_kc = T_DO_KC - 1;
                    khoang_cach = Do_Khoang_Cach();
                    Xet_Nguoi_Gan();
                }
            }

            RTC_Cap_Nhat();                 // doc DS1302 -> gio, ngay, nhip giay cho hen gio

            Dieu_Khien_Quat();
            Canh_Bao();
            Den_Canh_Bao();

            if(tb_cnt > 0)                  // thong bao tu tat
            {
                tb_cnt--;
                can_ve = 1;
            }

            if(mk_loi > 0)                  // "SAI MAT KHAU" tu tat
            {
                mk_loi--;
                can_ve = 1;
            }

            // ve lai moi 100ms de gio thuc / dem nguoc cap nhat o moi man hinh (tru nhap so, mat khau)
            if(man_hinh != MH_NHAP && man_hinh != MH_MATKHAU)
                can_ve = 1;
        }

        // ---- moi 1s (theo DS1302) : dem nguoc hen gio ----
        while(T_cho > 0)
        {
            T_cho--;
            Tick_1s();

            if(man_hinh != MH_NHAP && man_hinh != MH_MATKHAU)
                can_ve = 1;
        }

        // ---- ve LCD (chi ghi ky tu thay doi) ----
        if(can_ve)
        {
            can_ve = 0;
            LCD_Ve();
        }
    }
}