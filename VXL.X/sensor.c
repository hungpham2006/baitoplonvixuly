/*
File:   sensor.c
Xu ly cam bien : DS1302, DHT11, HC-SR04, FC-51
(FC-51 duoc quet moi 1ms trong ngat Timer2 o main.c, o day chi xu ly co bao + chong nhan doi)
*/

#include "main.h"
#include "sensor.h"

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
// FC-51 CAM UNG TAY
// Ngat Timer2 (main.c) dat co_ngat khi OUT = 0 on dinh >= 5ms.
// Ham nay xoa co va loc chong nhan doi : 2 lan vay phai cach nhau >= T_VAY (ms)
//==================================================
unsigned char FC51_Co_Tay(unsigned char cho_phep)
{
    if(!co_ngat)
        return 0;

    co_ngat = 0;
    if(cho_phep && (unsigned int)(ms - t_vay) >= T_VAY)
    {
        t_vay = ms;
        return 1;
    }
    return 0;
}
