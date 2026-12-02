/*
File:   button.c
Quet nut nhan, chong rung va xu ly nhan giu
*/

#include "main.h"
#include "button.h"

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
unsigned char Doc_Phim(void)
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
