/*
File:   control.c
Logic chuong trinh : AUTO / THU CONG, PWM quat, hen gio, canh bao, mat khau,
                     xu ly phim va dieu huong menu
*/

#include "main.h"
#include "control.h"
#include "display.h"
#include "sensor.h"

//==================================================
// BANG HANG DIEU KHIEN (nam trong flash)
//==================================================
// gioi han / buoc / mac dinh cua cac thong so (chi so = TOCDO..KCACH)
// TOC DO toi thieu 10% de che do ON luon co quat chay
const unsigned char CF_MIN[6]  = {0,  10, 0, 10, 20,   5};
const unsigned char CF_MAX[6]  = {0, 100, 0, 50, 50, 100};
const unsigned char CF_BUOC[6] = {0,  10, 0,  1,  1,   5};
const unsigned char CF_MD[6]   = {0, 100, 0, 30, 35,  20};

// buoc tang/giam hen gio theo vi tri: 10 phut, 1 phut, 10 giay, 1 giay
const unsigned int buoc_gio[4] = {600, 60, 10, 1};

const unsigned char MAT_KHAU[4] = {'1', '2', '3', '4'};   // doi tuy y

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
