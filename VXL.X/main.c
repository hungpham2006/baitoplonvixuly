/*
File:   main.c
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

CAU TRUC FILE :
   main.c      cau hinh PIC, bien chung, ngat Timer2, khoi tao module, vong lap chinh
   main.h      khai bao chan, ma phim, hang so, extern bien chung
   sensor.c/h  DHT11, HC-SR04, FC-51, DS1302
   display.c/h LCD, man hinh chinh, menu, thong bao, hieu ung
   button.c/h  quet nut nhan, chong rung, nhan giu
   control.c/h AUTO/MANUAL, PWM quat, hen gio, canh bao, mat khau, xu ly phim
*/

#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = OFF
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#include "main.h"
#include "sensor.h"
#include "display.h"
#include "button.h"
#include "control.h"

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
        if(FC51_Co_Tay(che_do == 0))        // loc chong nhan doi nam trong sensor.c
            Doi_Quat();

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