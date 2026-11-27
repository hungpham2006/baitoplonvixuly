# 1 "newmain.c"
# 1 "<built-in>" 1
# 1 "<built-in>" 3
# 295 "<built-in>" 3
# 1 "<command line>" 1
# 1 "<built-in>" 2
# 1 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include/language_support.h" 1 3
# 2 "<built-in>" 2
# 1 "newmain.c" 2
# 93 "newmain.c"
#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = OFF
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

# 1 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include/xc.h" 1 3
# 18 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include/xc.h" 3
extern const char __xc8_OPTIM_SPEED;

extern double __fpnormalize(double);


# 1 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/xc8debug.h" 1 3



# 1 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/stdlib.h" 1 3



# 1 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/musl_xc8.h" 1 3
# 5 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/stdlib.h" 2 3





# 1 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/features.h" 1 3
# 11 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/stdlib.h" 2 3
# 21 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/stdlib.h" 3
# 1 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/bits/alltypes.h" 1 3
# 24 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/bits/alltypes.h" 3
typedef long int wchar_t;
# 128 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/bits/alltypes.h" 3
typedef unsigned size_t;
# 174 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/bits/alltypes.h" 3
typedef __int24 int24_t;
# 210 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/bits/alltypes.h" 3
typedef __uint24 uint24_t;
# 22 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/stdlib.h" 2 3

int atoi (const char *);
long atol (const char *);



double atof (const char *);


float strtof (const char *restrict, char **restrict);
double strtod (const char *restrict, char **restrict);
long double strtold (const char *restrict, char **restrict);



long strtol (const char *restrict, char **restrict, int);
unsigned long strtoul (const char *restrict, char **restrict, int);





unsigned long __strtoxl(const char * s, char ** endptr, int base, char is_signed);
# 55 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/stdlib.h" 3
int rand (void);
void srand (unsigned);

void *malloc (size_t);
void *calloc (size_t, size_t);
void *realloc (void *, size_t);
void free (void *);

          void abort (void);
int atexit (void (*) (void));
          void exit (int);
          void _Exit (int);

void *bsearch (const void *, const void *, size_t, size_t, int (*)(const void *, const void *));







__attribute__((nonreentrant)) void qsort (void *, size_t, size_t, int (*)(const void *, const void *));

int abs (int);
long labs (long);




typedef struct { int quot, rem; } div_t;
typedef struct { long quot, rem; } ldiv_t;




div_t div (int, int);
ldiv_t ldiv (long, long);




typedef struct { unsigned int quot, rem; } udiv_t;
typedef struct { unsigned long quot, rem; } uldiv_t;
udiv_t udiv (unsigned int, unsigned int);
uldiv_t uldiv (unsigned long, unsigned long);
# 5 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/xc8debug.h" 2 3







#pragma intrinsic(__builtin_software_breakpoint)
extern void __builtin_software_breakpoint(void);
# 24 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include/xc.h" 2 3
# 1 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include/builtins.h" 1 3



# 1 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/stdint.h" 1 3
# 26 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/stdint.h" 3
# 1 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/bits/alltypes.h" 1 3
# 133 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/bits/alltypes.h" 3
typedef unsigned short uintptr_t;
# 148 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/bits/alltypes.h" 3
typedef short intptr_t;
# 164 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/bits/alltypes.h" 3
typedef signed char int8_t;




typedef short int16_t;
# 179 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/bits/alltypes.h" 3
typedef long int32_t;
# 192 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/bits/alltypes.h" 3
typedef int32_t intmax_t;







typedef unsigned char uint8_t;




typedef unsigned short uint16_t;
# 215 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/bits/alltypes.h" 3
typedef unsigned long uint32_t;
# 233 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/bits/alltypes.h" 3
typedef uint32_t uintmax_t;
# 27 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/stdint.h" 2 3

typedef int8_t int_fast8_t;




typedef int8_t int_least8_t;
typedef int16_t int_least16_t;

typedef int24_t int_least24_t;
typedef int24_t int_fast24_t;

typedef int32_t int_least32_t;




typedef uint8_t uint_fast8_t;




typedef uint8_t uint_least8_t;
typedef uint16_t uint_least16_t;

typedef uint24_t uint_least24_t;
typedef uint24_t uint_fast24_t;

typedef uint32_t uint_least32_t;
# 148 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/stdint.h" 3
# 1 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/bits/stdint.h" 1 3
typedef int16_t int_fast16_t;
typedef int32_t int_fast32_t;
typedef uint16_t uint_fast16_t;
typedef uint32_t uint_fast32_t;
# 149 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include\\c99/stdint.h" 2 3
# 5 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include/builtins.h" 2 3


#pragma intrinsic(__nop)
extern void __nop(void);
# 19 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include/builtins.h" 3
#pragma intrinsic(_delay)
extern __attribute__((nonreentrant)) void _delay(uint32_t);
#pragma intrinsic(_delaywdt)
extern __attribute__((nonreentrant)) void _delaywdt(uint32_t);
# 25 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include/xc.h" 2 3



# 1 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include/pic.h" 1 3



# 1 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include/xc.h" 1 3
# 5 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include/pic.h" 2 3






# 1 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include/pic_chip_select.h" 1 3
# 350 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include/pic_chip_select.h" 3
# 1 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 1 3
# 36 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char INDF __attribute__((address(0x000)));

__asm("INDF equ 00h");




extern volatile unsigned char TMR0 __attribute__((address(0x001)));

__asm("TMR0 equ 01h");




extern volatile unsigned char PCL __attribute__((address(0x002)));

__asm("PCL equ 02h");




extern volatile unsigned char STATUS __attribute__((address(0x003)));

__asm("STATUS equ 03h");


typedef union {
    struct {
        unsigned C :1;
        unsigned DC :1;
        unsigned Z :1;
        unsigned nPD :1;
        unsigned nTO :1;
        unsigned RP :2;
        unsigned IRP :1;
    };
    struct {
        unsigned :5;
        unsigned RP0 :1;
        unsigned RP1 :1;
    };
    struct {
        unsigned CARRY :1;
        unsigned :1;
        unsigned ZERO :1;
    };
} STATUSbits_t;
extern volatile STATUSbits_t STATUSbits __attribute__((address(0x003)));
# 143 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char FSR __attribute__((address(0x004)));

__asm("FSR equ 04h");




extern volatile unsigned char PORTA __attribute__((address(0x005)));

__asm("PORTA equ 05h");


typedef union {
    struct {
        unsigned RA0 :1;
        unsigned RA1 :1;
        unsigned RA2 :1;
        unsigned RA3 :1;
        unsigned RA4 :1;
        unsigned RA5 :1;
    };
} PORTAbits_t;
extern volatile PORTAbits_t PORTAbits __attribute__((address(0x005)));
# 200 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char PORTB __attribute__((address(0x006)));

__asm("PORTB equ 06h");


typedef union {
    struct {
        unsigned RB0 :1;
        unsigned RB1 :1;
        unsigned RB2 :1;
        unsigned RB3 :1;
        unsigned RB4 :1;
        unsigned RB5 :1;
        unsigned RB6 :1;
        unsigned RB7 :1;
    };
} PORTBbits_t;
extern volatile PORTBbits_t PORTBbits __attribute__((address(0x006)));
# 262 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char PORTC __attribute__((address(0x007)));

__asm("PORTC equ 07h");


typedef union {
    struct {
        unsigned RC0 :1;
        unsigned RC1 :1;
        unsigned RC2 :1;
        unsigned RC3 :1;
        unsigned RC4 :1;
        unsigned RC5 :1;
        unsigned RC6 :1;
        unsigned RC7 :1;
    };
} PORTCbits_t;
extern volatile PORTCbits_t PORTCbits __attribute__((address(0x007)));
# 324 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char PORTD __attribute__((address(0x008)));

__asm("PORTD equ 08h");


typedef union {
    struct {
        unsigned RD0 :1;
        unsigned RD1 :1;
        unsigned RD2 :1;
        unsigned RD3 :1;
        unsigned RD4 :1;
        unsigned RD5 :1;
        unsigned RD6 :1;
        unsigned RD7 :1;
    };
} PORTDbits_t;
extern volatile PORTDbits_t PORTDbits __attribute__((address(0x008)));
# 386 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char PORTE __attribute__((address(0x009)));

__asm("PORTE equ 09h");


typedef union {
    struct {
        unsigned RE0 :1;
        unsigned RE1 :1;
        unsigned RE2 :1;
    };
} PORTEbits_t;
extern volatile PORTEbits_t PORTEbits __attribute__((address(0x009)));
# 418 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char PCLATH __attribute__((address(0x00A)));

__asm("PCLATH equ 0Ah");


typedef union {
    struct {
        unsigned PCLATH :5;
    };
} PCLATHbits_t;
extern volatile PCLATHbits_t PCLATHbits __attribute__((address(0x00A)));
# 438 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char INTCON __attribute__((address(0x00B)));

__asm("INTCON equ 0Bh");


typedef union {
    struct {
        unsigned RBIF :1;
        unsigned INTF :1;
        unsigned TMR0IF :1;
        unsigned RBIE :1;
        unsigned INTE :1;
        unsigned TMR0IE :1;
        unsigned PEIE :1;
        unsigned GIE :1;
    };
    struct {
        unsigned :2;
        unsigned T0IF :1;
        unsigned :2;
        unsigned T0IE :1;
    };
} INTCONbits_t;
extern volatile INTCONbits_t INTCONbits __attribute__((address(0x00B)));
# 516 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char PIR1 __attribute__((address(0x00C)));

__asm("PIR1 equ 0Ch");


typedef union {
    struct {
        unsigned TMR1IF :1;
        unsigned TMR2IF :1;
        unsigned CCP1IF :1;
        unsigned SSPIF :1;
        unsigned TXIF :1;
        unsigned RCIF :1;
        unsigned ADIF :1;
        unsigned PSPIF :1;
    };
} PIR1bits_t;
extern volatile PIR1bits_t PIR1bits __attribute__((address(0x00C)));
# 578 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char PIR2 __attribute__((address(0x00D)));

__asm("PIR2 equ 0Dh");


typedef union {
    struct {
        unsigned CCP2IF :1;
        unsigned :2;
        unsigned BCLIF :1;
        unsigned EEIF :1;
        unsigned :1;
        unsigned CMIF :1;
    };
} PIR2bits_t;
extern volatile PIR2bits_t PIR2bits __attribute__((address(0x00D)));
# 618 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned short TMR1 __attribute__((address(0x00E)));

__asm("TMR1 equ 0Eh");




extern volatile unsigned char TMR1L __attribute__((address(0x00E)));

__asm("TMR1L equ 0Eh");




extern volatile unsigned char TMR1H __attribute__((address(0x00F)));

__asm("TMR1H equ 0Fh");




extern volatile unsigned char T1CON __attribute__((address(0x010)));

__asm("T1CON equ 010h");


typedef union {
    struct {
        unsigned TMR1ON :1;
        unsigned TMR1CS :1;
        unsigned nT1SYNC :1;
        unsigned T1OSCEN :1;
        unsigned T1CKPS :2;
    };
    struct {
        unsigned :2;
        unsigned T1SYNC :1;
        unsigned :1;
        unsigned T1CKPS0 :1;
        unsigned T1CKPS1 :1;
    };
    struct {
        unsigned :2;
        unsigned T1INSYNC :1;
    };
} T1CONbits_t;
extern volatile T1CONbits_t T1CONbits __attribute__((address(0x010)));
# 714 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char TMR2 __attribute__((address(0x011)));

__asm("TMR2 equ 011h");




extern volatile unsigned char T2CON __attribute__((address(0x012)));

__asm("T2CON equ 012h");


typedef union {
    struct {
        unsigned T2CKPS :2;
        unsigned TMR2ON :1;
        unsigned TOUTPS :4;
    };
    struct {
        unsigned T2CKPS0 :1;
        unsigned T2CKPS1 :1;
        unsigned :1;
        unsigned TOUTPS0 :1;
        unsigned TOUTPS1 :1;
        unsigned TOUTPS2 :1;
        unsigned TOUTPS3 :1;
    };
} T2CONbits_t;
extern volatile T2CONbits_t T2CONbits __attribute__((address(0x012)));
# 792 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char SSPBUF __attribute__((address(0x013)));

__asm("SSPBUF equ 013h");




extern volatile unsigned char SSPCON __attribute__((address(0x014)));

__asm("SSPCON equ 014h");


typedef union {
    struct {
        unsigned SSPM :4;
        unsigned CKP :1;
        unsigned SSPEN :1;
        unsigned SSPOV :1;
        unsigned WCOL :1;
    };
    struct {
        unsigned SSPM0 :1;
        unsigned SSPM1 :1;
        unsigned SSPM2 :1;
        unsigned SSPM3 :1;
    };
} SSPCONbits_t;
extern volatile SSPCONbits_t SSPCONbits __attribute__((address(0x014)));
# 869 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned short CCPR1 __attribute__((address(0x015)));

__asm("CCPR1 equ 015h");




extern volatile unsigned char CCPR1L __attribute__((address(0x015)));

__asm("CCPR1L equ 015h");




extern volatile unsigned char CCPR1H __attribute__((address(0x016)));

__asm("CCPR1H equ 016h");




extern volatile unsigned char CCP1CON __attribute__((address(0x017)));

__asm("CCP1CON equ 017h");


typedef union {
    struct {
        unsigned CCP1M :4;
        unsigned CCP1Y :1;
        unsigned CCP1X :1;
    };
    struct {
        unsigned CCP1M0 :1;
        unsigned CCP1M1 :1;
        unsigned CCP1M2 :1;
        unsigned CCP1M3 :1;
    };
} CCP1CONbits_t;
extern volatile CCP1CONbits_t CCP1CONbits __attribute__((address(0x017)));
# 948 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char RCSTA __attribute__((address(0x018)));

__asm("RCSTA equ 018h");


typedef union {
    struct {
        unsigned RX9D :1;
        unsigned OERR :1;
        unsigned FERR :1;
        unsigned ADDEN :1;
        unsigned CREN :1;
        unsigned SREN :1;
        unsigned RX9 :1;
        unsigned SPEN :1;
    };
    struct {
        unsigned RCD8 :1;
        unsigned :5;
        unsigned RC9 :1;
    };
    struct {
        unsigned :6;
        unsigned nRC8 :1;
    };
    struct {
        unsigned :6;
        unsigned RC8_9 :1;
    };
} RCSTAbits_t;
extern volatile RCSTAbits_t RCSTAbits __attribute__((address(0x018)));
# 1043 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char TXREG __attribute__((address(0x019)));

__asm("TXREG equ 019h");




extern volatile unsigned char RCREG __attribute__((address(0x01A)));

__asm("RCREG equ 01Ah");




extern volatile unsigned short CCPR2 __attribute__((address(0x01B)));

__asm("CCPR2 equ 01Bh");




extern volatile unsigned char CCPR2L __attribute__((address(0x01B)));

__asm("CCPR2L equ 01Bh");




extern volatile unsigned char CCPR2H __attribute__((address(0x01C)));

__asm("CCPR2H equ 01Ch");




extern volatile unsigned char CCP2CON __attribute__((address(0x01D)));

__asm("CCP2CON equ 01Dh");


typedef union {
    struct {
        unsigned CCP2M :4;
        unsigned CCP2Y :1;
        unsigned CCP2X :1;
    };
    struct {
        unsigned CCP2M0 :1;
        unsigned CCP2M1 :1;
        unsigned CCP2M2 :1;
        unsigned CCP2M3 :1;
    };
} CCP2CONbits_t;
extern volatile CCP2CONbits_t CCP2CONbits __attribute__((address(0x01D)));
# 1136 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char ADRESH __attribute__((address(0x01E)));

__asm("ADRESH equ 01Eh");




extern volatile unsigned char ADCON0 __attribute__((address(0x01F)));

__asm("ADCON0 equ 01Fh");


typedef union {
    struct {
        unsigned ADON :1;
        unsigned :1;
        unsigned GO_nDONE :1;
        unsigned CHS :3;
        unsigned ADCS :2;
    };
    struct {
        unsigned :2;
        unsigned GO :1;
        unsigned CHS0 :1;
        unsigned CHS1 :1;
        unsigned CHS2 :1;
        unsigned ADCS0 :1;
        unsigned ADCS1 :1;
    };
    struct {
        unsigned :2;
        unsigned nDONE :1;
    };
    struct {
        unsigned :2;
        unsigned GO_DONE :1;
    };
} ADCON0bits_t;
extern volatile ADCON0bits_t ADCON0bits __attribute__((address(0x01F)));
# 1239 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char OPTION_REG __attribute__((address(0x081)));

__asm("OPTION_REG equ 081h");


typedef union {
    struct {
        unsigned PS :3;
        unsigned PSA :1;
        unsigned T0SE :1;
        unsigned T0CS :1;
        unsigned INTEDG :1;
        unsigned nRBPU :1;
    };
    struct {
        unsigned PS0 :1;
        unsigned PS1 :1;
        unsigned PS2 :1;
    };
} OPTION_REGbits_t;
extern volatile OPTION_REGbits_t OPTION_REGbits __attribute__((address(0x081)));
# 1309 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char TRISA __attribute__((address(0x085)));

__asm("TRISA equ 085h");


typedef union {
    struct {
        unsigned TRISA0 :1;
        unsigned TRISA1 :1;
        unsigned TRISA2 :1;
        unsigned TRISA3 :1;
        unsigned TRISA4 :1;
        unsigned TRISA5 :1;
    };
} TRISAbits_t;
extern volatile TRISAbits_t TRISAbits __attribute__((address(0x085)));
# 1359 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char TRISB __attribute__((address(0x086)));

__asm("TRISB equ 086h");


typedef union {
    struct {
        unsigned TRISB0 :1;
        unsigned TRISB1 :1;
        unsigned TRISB2 :1;
        unsigned TRISB3 :1;
        unsigned TRISB4 :1;
        unsigned TRISB5 :1;
        unsigned TRISB6 :1;
        unsigned TRISB7 :1;
    };
} TRISBbits_t;
extern volatile TRISBbits_t TRISBbits __attribute__((address(0x086)));
# 1421 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char TRISC __attribute__((address(0x087)));

__asm("TRISC equ 087h");


typedef union {
    struct {
        unsigned TRISC0 :1;
        unsigned TRISC1 :1;
        unsigned TRISC2 :1;
        unsigned TRISC3 :1;
        unsigned TRISC4 :1;
        unsigned TRISC5 :1;
        unsigned TRISC6 :1;
        unsigned TRISC7 :1;
    };
} TRISCbits_t;
extern volatile TRISCbits_t TRISCbits __attribute__((address(0x087)));
# 1483 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char TRISD __attribute__((address(0x088)));

__asm("TRISD equ 088h");


typedef union {
    struct {
        unsigned TRISD0 :1;
        unsigned TRISD1 :1;
        unsigned TRISD2 :1;
        unsigned TRISD3 :1;
        unsigned TRISD4 :1;
        unsigned TRISD5 :1;
        unsigned TRISD6 :1;
        unsigned TRISD7 :1;
    };
} TRISDbits_t;
extern volatile TRISDbits_t TRISDbits __attribute__((address(0x088)));
# 1545 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char TRISE __attribute__((address(0x089)));

__asm("TRISE equ 089h");


typedef union {
    struct {
        unsigned TRISE0 :1;
        unsigned TRISE1 :1;
        unsigned TRISE2 :1;
        unsigned :1;
        unsigned PSPMODE :1;
        unsigned IBOV :1;
        unsigned OBF :1;
        unsigned IBF :1;
    };
} TRISEbits_t;
extern volatile TRISEbits_t TRISEbits __attribute__((address(0x089)));
# 1602 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char PIE1 __attribute__((address(0x08C)));

__asm("PIE1 equ 08Ch");


typedef union {
    struct {
        unsigned TMR1IE :1;
        unsigned TMR2IE :1;
        unsigned CCP1IE :1;
        unsigned SSPIE :1;
        unsigned TXIE :1;
        unsigned RCIE :1;
        unsigned ADIE :1;
        unsigned PSPIE :1;
    };
} PIE1bits_t;
extern volatile PIE1bits_t PIE1bits __attribute__((address(0x08C)));
# 1664 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char PIE2 __attribute__((address(0x08D)));

__asm("PIE2 equ 08Dh");


typedef union {
    struct {
        unsigned CCP2IE :1;
        unsigned :2;
        unsigned BCLIE :1;
        unsigned EEIE :1;
        unsigned :1;
        unsigned CMIE :1;
    };
} PIE2bits_t;
extern volatile PIE2bits_t PIE2bits __attribute__((address(0x08D)));
# 1704 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char PCON __attribute__((address(0x08E)));

__asm("PCON equ 08Eh");


typedef union {
    struct {
        unsigned nBOR :1;
        unsigned nPOR :1;
    };
    struct {
        unsigned nBO :1;
    };
} PCONbits_t;
extern volatile PCONbits_t PCONbits __attribute__((address(0x08E)));
# 1738 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char SSPCON2 __attribute__((address(0x091)));

__asm("SSPCON2 equ 091h");


typedef union {
    struct {
        unsigned SEN :1;
        unsigned RSEN :1;
        unsigned PEN :1;
        unsigned RCEN :1;
        unsigned ACKEN :1;
        unsigned ACKDT :1;
        unsigned ACKSTAT :1;
        unsigned GCEN :1;
    };
} SSPCON2bits_t;
extern volatile SSPCON2bits_t SSPCON2bits __attribute__((address(0x091)));
# 1800 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char PR2 __attribute__((address(0x092)));

__asm("PR2 equ 092h");




extern volatile unsigned char SSPADD __attribute__((address(0x093)));

__asm("SSPADD equ 093h");




extern volatile unsigned char SSPSTAT __attribute__((address(0x094)));

__asm("SSPSTAT equ 094h");


typedef union {
    struct {
        unsigned BF :1;
        unsigned UA :1;
        unsigned R_nW :1;
        unsigned S :1;
        unsigned P :1;
        unsigned D_nA :1;
        unsigned CKE :1;
        unsigned SMP :1;
    };
    struct {
        unsigned :2;
        unsigned R :1;
        unsigned :2;
        unsigned D :1;
    };
    struct {
        unsigned :2;
        unsigned I2C_READ :1;
        unsigned I2C_START :1;
        unsigned I2C_STOP :1;
        unsigned I2C_DATA :1;
    };
    struct {
        unsigned :2;
        unsigned nW :1;
        unsigned :2;
        unsigned nA :1;
    };
    struct {
        unsigned :2;
        unsigned nWRITE :1;
        unsigned :2;
        unsigned nADDRESS :1;
    };
    struct {
        unsigned :2;
        unsigned R_W :1;
        unsigned :2;
        unsigned D_A :1;
    };
    struct {
        unsigned :2;
        unsigned READ_WRITE :1;
        unsigned :2;
        unsigned DATA_ADDRESS :1;
    };
} SSPSTATbits_t;
extern volatile SSPSTATbits_t SSPSTATbits __attribute__((address(0x094)));
# 1983 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char TXSTA __attribute__((address(0x098)));

__asm("TXSTA equ 098h");


typedef union {
    struct {
        unsigned TX9D :1;
        unsigned TRMT :1;
        unsigned BRGH :1;
        unsigned :1;
        unsigned SYNC :1;
        unsigned TXEN :1;
        unsigned TX9 :1;
        unsigned CSRC :1;
    };
    struct {
        unsigned TXD8 :1;
        unsigned :5;
        unsigned nTX8 :1;
    };
    struct {
        unsigned :6;
        unsigned TX8_9 :1;
    };
} TXSTAbits_t;
extern volatile TXSTAbits_t TXSTAbits __attribute__((address(0x098)));
# 2064 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char SPBRG __attribute__((address(0x099)));

__asm("SPBRG equ 099h");




extern volatile unsigned char CMCON __attribute__((address(0x09C)));

__asm("CMCON equ 09Ch");


typedef union {
    struct {
        unsigned CM :3;
        unsigned CIS :1;
        unsigned C1INV :1;
        unsigned C2INV :1;
        unsigned C1OUT :1;
        unsigned C2OUT :1;
    };
    struct {
        unsigned CM0 :1;
        unsigned CM1 :1;
        unsigned CM2 :1;
    };
} CMCONbits_t;
extern volatile CMCONbits_t CMCONbits __attribute__((address(0x09C)));
# 2141 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char CVRCON __attribute__((address(0x09D)));

__asm("CVRCON equ 09Dh");


typedef union {
    struct {
        unsigned CVR :4;
        unsigned :1;
        unsigned CVRR :1;
        unsigned CVROE :1;
        unsigned CVREN :1;
    };
    struct {
        unsigned CVR0 :1;
        unsigned CVR1 :1;
        unsigned CVR2 :1;
        unsigned CVR3 :1;
    };
} CVRCONbits_t;
extern volatile CVRCONbits_t CVRCONbits __attribute__((address(0x09D)));
# 2206 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char ADRESL __attribute__((address(0x09E)));

__asm("ADRESL equ 09Eh");




extern volatile unsigned char ADCON1 __attribute__((address(0x09F)));

__asm("ADCON1 equ 09Fh");


typedef union {
    struct {
        unsigned PCFG :4;
        unsigned :2;
        unsigned ADCS2 :1;
        unsigned ADFM :1;
    };
    struct {
        unsigned PCFG0 :1;
        unsigned PCFG1 :1;
        unsigned PCFG2 :1;
        unsigned PCFG3 :1;
    };
} ADCON1bits_t;
extern volatile ADCON1bits_t ADCON1bits __attribute__((address(0x09F)));
# 2272 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char EEDATA __attribute__((address(0x10C)));

__asm("EEDATA equ 010Ch");




extern volatile unsigned char EEADR __attribute__((address(0x10D)));

__asm("EEADR equ 010Dh");




extern volatile unsigned char EEDATH __attribute__((address(0x10E)));

__asm("EEDATH equ 010Eh");




extern volatile unsigned char EEADRH __attribute__((address(0x10F)));

__asm("EEADRH equ 010Fh");




extern volatile unsigned char EECON1 __attribute__((address(0x18C)));

__asm("EECON1 equ 018Ch");


typedef union {
    struct {
        unsigned RD :1;
        unsigned WR :1;
        unsigned WREN :1;
        unsigned WRERR :1;
        unsigned :3;
        unsigned EEPGD :1;
    };
} EECON1bits_t;
extern volatile EECON1bits_t EECON1bits __attribute__((address(0x18C)));
# 2345 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile unsigned char EECON2 __attribute__((address(0x18D)));

__asm("EECON2 equ 018Dh");
# 2362 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include\\proc/pic16f877a.h" 3
extern volatile __bit ACKDT __attribute__((address(0x48D)));


extern volatile __bit ACKEN __attribute__((address(0x48C)));


extern volatile __bit ACKSTAT __attribute__((address(0x48E)));


extern volatile __bit ADCS0 __attribute__((address(0xFE)));


extern volatile __bit ADCS1 __attribute__((address(0xFF)));


extern volatile __bit ADCS2 __attribute__((address(0x4FE)));


extern volatile __bit ADDEN __attribute__((address(0xC3)));


extern volatile __bit ADFM __attribute__((address(0x4FF)));


extern volatile __bit ADIE __attribute__((address(0x466)));


extern volatile __bit ADIF __attribute__((address(0x66)));


extern volatile __bit ADON __attribute__((address(0xF8)));


extern volatile __bit BCLIE __attribute__((address(0x46B)));


extern volatile __bit BCLIF __attribute__((address(0x6B)));


extern volatile __bit BF __attribute__((address(0x4A0)));


extern volatile __bit BRGH __attribute__((address(0x4C2)));


extern volatile __bit C1INV __attribute__((address(0x4E4)));


extern volatile __bit C1OUT __attribute__((address(0x4E6)));


extern volatile __bit C2INV __attribute__((address(0x4E5)));


extern volatile __bit C2OUT __attribute__((address(0x4E7)));


extern volatile __bit CARRY __attribute__((address(0x18)));


extern volatile __bit CCP1IE __attribute__((address(0x462)));


extern volatile __bit CCP1IF __attribute__((address(0x62)));


extern volatile __bit CCP1M0 __attribute__((address(0xB8)));


extern volatile __bit CCP1M1 __attribute__((address(0xB9)));


extern volatile __bit CCP1M2 __attribute__((address(0xBA)));


extern volatile __bit CCP1M3 __attribute__((address(0xBB)));


extern volatile __bit CCP1X __attribute__((address(0xBD)));


extern volatile __bit CCP1Y __attribute__((address(0xBC)));


extern volatile __bit CCP2IE __attribute__((address(0x468)));


extern volatile __bit CCP2IF __attribute__((address(0x68)));


extern volatile __bit CCP2M0 __attribute__((address(0xE8)));


extern volatile __bit CCP2M1 __attribute__((address(0xE9)));


extern volatile __bit CCP2M2 __attribute__((address(0xEA)));


extern volatile __bit CCP2M3 __attribute__((address(0xEB)));


extern volatile __bit CCP2X __attribute__((address(0xED)));


extern volatile __bit CCP2Y __attribute__((address(0xEC)));


extern volatile __bit CHS0 __attribute__((address(0xFB)));


extern volatile __bit CHS1 __attribute__((address(0xFC)));


extern volatile __bit CHS2 __attribute__((address(0xFD)));


extern volatile __bit CIS __attribute__((address(0x4E3)));


extern volatile __bit CKE __attribute__((address(0x4A6)));


extern volatile __bit CKP __attribute__((address(0xA4)));


extern volatile __bit CM0 __attribute__((address(0x4E0)));


extern volatile __bit CM1 __attribute__((address(0x4E1)));


extern volatile __bit CM2 __attribute__((address(0x4E2)));


extern volatile __bit CMIE __attribute__((address(0x46E)));


extern volatile __bit CMIF __attribute__((address(0x6E)));


extern volatile __bit CREN __attribute__((address(0xC4)));


extern volatile __bit CSRC __attribute__((address(0x4C7)));


extern volatile __bit CVR0 __attribute__((address(0x4E8)));


extern volatile __bit CVR1 __attribute__((address(0x4E9)));


extern volatile __bit CVR2 __attribute__((address(0x4EA)));


extern volatile __bit CVR3 __attribute__((address(0x4EB)));


extern volatile __bit CVREN __attribute__((address(0x4EF)));


extern volatile __bit CVROE __attribute__((address(0x4EE)));


extern volatile __bit CVRR __attribute__((address(0x4ED)));


extern volatile __bit DATA_ADDRESS __attribute__((address(0x4A5)));


extern volatile __bit DC __attribute__((address(0x19)));


extern volatile __bit D_A __attribute__((address(0x4A5)));


extern volatile __bit D_nA __attribute__((address(0x4A5)));


extern volatile __bit EEIE __attribute__((address(0x46C)));


extern volatile __bit EEIF __attribute__((address(0x6C)));


extern volatile __bit EEPGD __attribute__((address(0xC67)));


extern volatile __bit FERR __attribute__((address(0xC2)));


extern volatile __bit GCEN __attribute__((address(0x48F)));


extern volatile __bit GIE __attribute__((address(0x5F)));


extern volatile __bit GO __attribute__((address(0xFA)));


extern volatile __bit GO_DONE __attribute__((address(0xFA)));


extern volatile __bit GO_nDONE __attribute__((address(0xFA)));


extern volatile __bit I2C_DATA __attribute__((address(0x4A5)));


extern volatile __bit I2C_READ __attribute__((address(0x4A2)));


extern volatile __bit I2C_START __attribute__((address(0x4A3)));


extern volatile __bit I2C_STOP __attribute__((address(0x4A4)));


extern volatile __bit IBF __attribute__((address(0x44F)));


extern volatile __bit IBOV __attribute__((address(0x44D)));


extern volatile __bit INTE __attribute__((address(0x5C)));


extern volatile __bit INTEDG __attribute__((address(0x40E)));


extern volatile __bit INTF __attribute__((address(0x59)));


extern volatile __bit IRP __attribute__((address(0x1F)));


extern volatile __bit OBF __attribute__((address(0x44E)));


extern volatile __bit OERR __attribute__((address(0xC1)));


extern volatile __bit PCFG0 __attribute__((address(0x4F8)));


extern volatile __bit PCFG1 __attribute__((address(0x4F9)));


extern volatile __bit PCFG2 __attribute__((address(0x4FA)));


extern volatile __bit PCFG3 __attribute__((address(0x4FB)));


extern volatile __bit PEIE __attribute__((address(0x5E)));


extern volatile __bit PEN __attribute__((address(0x48A)));


extern volatile __bit PS0 __attribute__((address(0x408)));


extern volatile __bit PS1 __attribute__((address(0x409)));


extern volatile __bit PS2 __attribute__((address(0x40A)));


extern volatile __bit PSA __attribute__((address(0x40B)));


extern volatile __bit PSPIE __attribute__((address(0x467)));


extern volatile __bit PSPIF __attribute__((address(0x67)));


extern volatile __bit PSPMODE __attribute__((address(0x44C)));


extern volatile __bit RA0 __attribute__((address(0x28)));


extern volatile __bit RA1 __attribute__((address(0x29)));


extern volatile __bit RA2 __attribute__((address(0x2A)));


extern volatile __bit RA3 __attribute__((address(0x2B)));


extern volatile __bit RA4 __attribute__((address(0x2C)));


extern volatile __bit RA5 __attribute__((address(0x2D)));


extern volatile __bit RB0 __attribute__((address(0x30)));


extern volatile __bit RB1 __attribute__((address(0x31)));


extern volatile __bit RB2 __attribute__((address(0x32)));


extern volatile __bit RB3 __attribute__((address(0x33)));


extern volatile __bit RB4 __attribute__((address(0x34)));


extern volatile __bit RB5 __attribute__((address(0x35)));


extern volatile __bit RB6 __attribute__((address(0x36)));


extern volatile __bit RB7 __attribute__((address(0x37)));


extern volatile __bit RBIE __attribute__((address(0x5B)));


extern volatile __bit RBIF __attribute__((address(0x58)));


extern volatile __bit RC0 __attribute__((address(0x38)));


extern volatile __bit RC1 __attribute__((address(0x39)));


extern volatile __bit RC2 __attribute__((address(0x3A)));


extern volatile __bit RC3 __attribute__((address(0x3B)));


extern volatile __bit RC4 __attribute__((address(0x3C)));


extern volatile __bit RC5 __attribute__((address(0x3D)));


extern volatile __bit RC6 __attribute__((address(0x3E)));


extern volatile __bit RC7 __attribute__((address(0x3F)));


extern volatile __bit RC8_9 __attribute__((address(0xC6)));


extern volatile __bit RC9 __attribute__((address(0xC6)));


extern volatile __bit RCD8 __attribute__((address(0xC0)));


extern volatile __bit RCEN __attribute__((address(0x48B)));


extern volatile __bit RCIE __attribute__((address(0x465)));


extern volatile __bit RCIF __attribute__((address(0x65)));


extern volatile __bit RD __attribute__((address(0xC60)));


extern volatile __bit RD0 __attribute__((address(0x40)));


extern volatile __bit RD1 __attribute__((address(0x41)));


extern volatile __bit RD2 __attribute__((address(0x42)));


extern volatile __bit RD3 __attribute__((address(0x43)));


extern volatile __bit RD4 __attribute__((address(0x44)));


extern volatile __bit RD5 __attribute__((address(0x45)));


extern volatile __bit RD6 __attribute__((address(0x46)));


extern volatile __bit RD7 __attribute__((address(0x47)));


extern volatile __bit RE0 __attribute__((address(0x48)));


extern volatile __bit RE1 __attribute__((address(0x49)));


extern volatile __bit RE2 __attribute__((address(0x4A)));


extern volatile __bit READ_WRITE __attribute__((address(0x4A2)));


extern volatile __bit RP0 __attribute__((address(0x1D)));


extern volatile __bit RP1 __attribute__((address(0x1E)));


extern volatile __bit RSEN __attribute__((address(0x489)));


extern volatile __bit RX9 __attribute__((address(0xC6)));


extern volatile __bit RX9D __attribute__((address(0xC0)));


extern volatile __bit R_W __attribute__((address(0x4A2)));


extern volatile __bit R_nW __attribute__((address(0x4A2)));


extern volatile __bit SEN __attribute__((address(0x488)));


extern volatile __bit SMP __attribute__((address(0x4A7)));


extern volatile __bit SPEN __attribute__((address(0xC7)));


extern volatile __bit SREN __attribute__((address(0xC5)));


extern volatile __bit SSPEN __attribute__((address(0xA5)));


extern volatile __bit SSPIE __attribute__((address(0x463)));


extern volatile __bit SSPIF __attribute__((address(0x63)));


extern volatile __bit SSPM0 __attribute__((address(0xA0)));


extern volatile __bit SSPM1 __attribute__((address(0xA1)));


extern volatile __bit SSPM2 __attribute__((address(0xA2)));


extern volatile __bit SSPM3 __attribute__((address(0xA3)));


extern volatile __bit SSPOV __attribute__((address(0xA6)));


extern volatile __bit SYNC __attribute__((address(0x4C4)));


extern volatile __bit T0CS __attribute__((address(0x40D)));


extern volatile __bit T0IE __attribute__((address(0x5D)));


extern volatile __bit T0IF __attribute__((address(0x5A)));


extern volatile __bit T0SE __attribute__((address(0x40C)));


extern volatile __bit T1CKPS0 __attribute__((address(0x84)));


extern volatile __bit T1CKPS1 __attribute__((address(0x85)));


extern volatile __bit T1INSYNC __attribute__((address(0x82)));


extern volatile __bit T1OSCEN __attribute__((address(0x83)));


extern volatile __bit T1SYNC __attribute__((address(0x82)));


extern volatile __bit T2CKPS0 __attribute__((address(0x90)));


extern volatile __bit T2CKPS1 __attribute__((address(0x91)));


extern volatile __bit TMR0IE __attribute__((address(0x5D)));


extern volatile __bit TMR0IF __attribute__((address(0x5A)));


extern volatile __bit TMR1CS __attribute__((address(0x81)));


extern volatile __bit TMR1IE __attribute__((address(0x460)));


extern volatile __bit TMR1IF __attribute__((address(0x60)));


extern volatile __bit TMR1ON __attribute__((address(0x80)));


extern volatile __bit TMR2IE __attribute__((address(0x461)));


extern volatile __bit TMR2IF __attribute__((address(0x61)));


extern volatile __bit TMR2ON __attribute__((address(0x92)));


extern volatile __bit TOUTPS0 __attribute__((address(0x93)));


extern volatile __bit TOUTPS1 __attribute__((address(0x94)));


extern volatile __bit TOUTPS2 __attribute__((address(0x95)));


extern volatile __bit TOUTPS3 __attribute__((address(0x96)));


extern volatile __bit TRISA0 __attribute__((address(0x428)));


extern volatile __bit TRISA1 __attribute__((address(0x429)));


extern volatile __bit TRISA2 __attribute__((address(0x42A)));


extern volatile __bit TRISA3 __attribute__((address(0x42B)));


extern volatile __bit TRISA4 __attribute__((address(0x42C)));


extern volatile __bit TRISA5 __attribute__((address(0x42D)));


extern volatile __bit TRISB0 __attribute__((address(0x430)));


extern volatile __bit TRISB1 __attribute__((address(0x431)));


extern volatile __bit TRISB2 __attribute__((address(0x432)));


extern volatile __bit TRISB3 __attribute__((address(0x433)));


extern volatile __bit TRISB4 __attribute__((address(0x434)));


extern volatile __bit TRISB5 __attribute__((address(0x435)));


extern volatile __bit TRISB6 __attribute__((address(0x436)));


extern volatile __bit TRISB7 __attribute__((address(0x437)));


extern volatile __bit TRISC0 __attribute__((address(0x438)));


extern volatile __bit TRISC1 __attribute__((address(0x439)));


extern volatile __bit TRISC2 __attribute__((address(0x43A)));


extern volatile __bit TRISC3 __attribute__((address(0x43B)));


extern volatile __bit TRISC4 __attribute__((address(0x43C)));


extern volatile __bit TRISC5 __attribute__((address(0x43D)));


extern volatile __bit TRISC6 __attribute__((address(0x43E)));


extern volatile __bit TRISC7 __attribute__((address(0x43F)));


extern volatile __bit TRISD0 __attribute__((address(0x440)));


extern volatile __bit TRISD1 __attribute__((address(0x441)));


extern volatile __bit TRISD2 __attribute__((address(0x442)));


extern volatile __bit TRISD3 __attribute__((address(0x443)));


extern volatile __bit TRISD4 __attribute__((address(0x444)));


extern volatile __bit TRISD5 __attribute__((address(0x445)));


extern volatile __bit TRISD6 __attribute__((address(0x446)));


extern volatile __bit TRISD7 __attribute__((address(0x447)));


extern volatile __bit TRISE0 __attribute__((address(0x448)));


extern volatile __bit TRISE1 __attribute__((address(0x449)));


extern volatile __bit TRISE2 __attribute__((address(0x44A)));


extern volatile __bit TRMT __attribute__((address(0x4C1)));


extern volatile __bit TX8_9 __attribute__((address(0x4C6)));


extern volatile __bit TX9 __attribute__((address(0x4C6)));


extern volatile __bit TX9D __attribute__((address(0x4C0)));


extern volatile __bit TXD8 __attribute__((address(0x4C0)));


extern volatile __bit TXEN __attribute__((address(0x4C5)));


extern volatile __bit TXIE __attribute__((address(0x464)));


extern volatile __bit TXIF __attribute__((address(0x64)));


extern volatile __bit UA __attribute__((address(0x4A1)));


extern volatile __bit WCOL __attribute__((address(0xA7)));


extern volatile __bit WR __attribute__((address(0xC61)));


extern volatile __bit WREN __attribute__((address(0xC62)));


extern volatile __bit WRERR __attribute__((address(0xC63)));


extern volatile __bit ZERO __attribute__((address(0x1A)));


extern volatile __bit nA __attribute__((address(0x4A5)));


extern volatile __bit nADDRESS __attribute__((address(0x4A5)));


extern volatile __bit nBO __attribute__((address(0x470)));


extern volatile __bit nBOR __attribute__((address(0x470)));


extern volatile __bit nDONE __attribute__((address(0xFA)));


extern volatile __bit nPD __attribute__((address(0x1B)));


extern volatile __bit nPOR __attribute__((address(0x471)));


extern volatile __bit nRBPU __attribute__((address(0x40F)));


extern volatile __bit nRC8 __attribute__((address(0xC6)));


extern volatile __bit nT1SYNC __attribute__((address(0x82)));


extern volatile __bit nTO __attribute__((address(0x1C)));


extern volatile __bit nTX8 __attribute__((address(0x4C6)));


extern volatile __bit nW __attribute__((address(0x4A2)));


extern volatile __bit nWRITE __attribute__((address(0x4A2)));
# 351 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include/pic_chip_select.h" 2 3
# 12 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include/pic.h" 2 3
# 60 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include/pic.h" 3
__attribute__((__unsupported__("The " "FLASH_READ" " macro function is no longer supported. Please use the MPLAB X MCC."))) unsigned char __flash_read(unsigned short addr);

__attribute__((__unsupported__("The " "FLASH_WRITE" " macro function is no longer supported. Please use the MPLAB X MCC."))) void __flash_write(unsigned short addr, unsigned short data);

__attribute__((__unsupported__("The " "FLASH_ERASE" " macro function is no longer supported. Please use the MPLAB X MCC."))) void __flash_erase(unsigned short addr);



# 1 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include/eeprom_routines.h" 1 3
# 114 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include/eeprom_routines.h" 3
extern void eeprom_write(unsigned char addr, unsigned char value);
extern unsigned char eeprom_read(unsigned char addr);
# 69 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include/pic.h" 2 3
# 103 "D:/pic/packs/Microchip/PIC16Fxxx_DFP/1.8.167/xc8\\pic\\include/pic.h" 3
extern __bank0 unsigned char __resetbits;
extern __bank0 __bit __powerdown;
extern __bank0 __bit __timeout;
# 29 "C:\\Program Files\\Microchip\\xc8\\v4.00\\pic\\include/xc.h" 2 3
# 103 "newmain.c" 2
# 216 "newmain.c"
const unsigned char CF_MIN[6] = {0, 10, 0, 10, 20, 5};
const unsigned char CF_MAX[6] = {0, 100, 0, 50, 50, 100};
const unsigned char CF_BUOC[6] = {0, 10, 0, 1, 1, 5};
const unsigned char CF_MD[6] = {0, 100, 0, 30, 35, 20};

const char TIEU_DE[6][16] =
{
    "", "TOC DO QUAT", "", "NGUONG BAT QUAT", "BAO DONG NHIET", "BAO KHOANG CACH"
};


const char TEN[14][9] =
{
    "CHE DO", "TOC DO", "HEN GIO", "CAI DAT",
    "AUTO", "THU CONG",
    "QUAT", "CB KC", "CB ND",
    "NG.QUAT", "BAO ND", "BAO KC", "DONG HO", "NGAY"
};


const char KD_STAGE[5][16] =
{
    "INSTALL DRIVER ",
    "LOAD SENSORS   ",
    "SYNC CLOCK     ",
    "INIT MOTOR     ",
    "INSTALL DONE!  "
};


const unsigned int buoc_gio[4] = {600, 60, 10, 1};


const unsigned char symbol[8][8] =
{
    {0x04,0x0A,0x0A,0x0A,0x0E,0x1F,0x1F,0x0E},
    {0x04,0x04,0x04,0x1F,0x04,0x04,0x04,0x00},
    {0x00,0x11,0x0A,0x04,0x0A,0x11,0x00,0x00},
    {0x1F,0x0E,0x04,0x04,0x0A,0x11,0x1F,0x00},
    {0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10},
    {0x18,0x18,0x18,0x18,0x18,0x18,0x18,0x18},
    {0x1C,0x1C,0x1C,0x1C,0x1C,0x1C,0x1C,0x1C},
    {0x1E,0x1E,0x1E,0x1E,0x1E,0x1E,0x1E,0x1E}
};

const unsigned char MAT_KHAU[4] = {'1', '2', '3', '4'};




unsigned char flag_100ms;
unsigned char co_ngat;
unsigned char fc_dem;
unsigned int ms;
unsigned char T_cho;


unsigned char rtc_h, rtc_m, rtc_s;
unsigned char rtc_d, rtc_mo, rtc_y;
unsigned char rtc_ok;
unsigned char rtc_ngay_ok;
unsigned char rtc_bad;
unsigned char rtc_s_cu;
unsigned char rtc_err;

unsigned int dem_100;
unsigned char spin;


unsigned char nhiet_do;
unsigned char dht_ok;
unsigned char dht_loi;
unsigned char dht_t;
unsigned char dem_nd;
unsigned char dem_kc;
unsigned int khoang_cach;


unsigned char che_do;
unsigned char quat_on;
unsigned char cb_kc_on;
unsigned char cb_nd_on;
unsigned char kc_en;
unsigned char nd_en;
unsigned char cfg[6];





unsigned char quat_tu_dong;
unsigned char auto_ep;
unsigned char tb_im;
unsigned char duty_hien_tai;
unsigned char duty_pwm;
unsigned char quat_kick;
unsigned char bz_cnt;
unsigned char bz_hen;
unsigned char bz_kc;
unsigned char bz_mk;
unsigned char kc_vp;


unsigned int t_vay;


unsigned int hen_gio;
unsigned char co_hen_gio;


unsigned char tb_loai;
unsigned char tb_cnt;


unsigned char mk_buf[4];
unsigned char mk_len;
unsigned char mk_cur;
unsigned char mk_sai;
unsigned char mk_khoa;
unsigned char mk_loi;


unsigned char man_hinh;
unsigned char man_cha;
unsigned char con_tro;
unsigned char dich;
unsigned int nhap_val;
unsigned char nhap_d, nhap_mo, nhap_y;
unsigned char tg_pos;
unsigned char can_ve;
unsigned char hu_cm;

char buf[17];
char dong_lcd[2][16];

void Dieu_Khien_Quat(void);




void Bao(unsigned char loai)
{
    tb_loai = loai;
    tb_cnt = 20;
    can_ve = 1;
}






void Cam_Bien_Dong_Bo(void)
{
    unsigned char nd, kc;

    nd = (che_do == 0 || cb_nd_on) ? 1 : 0;
    kc = (che_do == 0 || cb_kc_on) ? 1 : 0;

    if(nd != nd_en)
    {
        nd_en = nd;
        if(nd)
            dem_nd = 0;
        else
        {
            nhiet_do = 0;
            dht_ok = 0;
            dht_loi = 0;
        }
    }

    if(kc != kc_en)
    {
        kc_en = kc;
        if(kc)
            dem_kc = 3;
        else
        {
            khoang_cach = 999;
            kc_vp = 0;
            bz_kc = 0;
            if(tb_cnt > 0 && tb_loai == 7)
                tb_cnt = 0;
        }
    }
}




void Dat_Che_Do(unsigned char m, unsigned char q)
{
    if(m == 1)
    {
        if(q == 2)
            quat_on = (che_do == 0) ? ((duty_hien_tai > 0) ? 1 : 0) : quat_on;
        else
            quat_on = q;

        if(cfg[1] < 10)
            cfg[1] = 100;
    }
    else
    {
        auto_ep = 0;
        tb_im = 30;
    }

    che_do = m;
    Cam_Bien_Dong_Bo();
    Dieu_Khien_Quat();
    can_ve = 1;
}







void __attribute__((picinterrupt(("")))) NGAT(void)
{
    if(TMR2IF)
    {
        TMR2IF = 0;

        ms++;


        if(RB1 == 0)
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
        if(dem_100 >= 100)
        {
            dem_100 = 0;
            flag_100ms = 1;
        }
    }
}





void LCD_4Bit(unsigned char n)
{
    RD4 = (n & 0x10) ? 1 : 0;
    RC7 = (n & 0x20) ? 1 : 0;
    RC6 = (n & 0x40) ? 1 : 0;
    RC5 = (n & 0x80) ? 1 : 0;

    RD5 = 1;
    _delay((unsigned long)((2)*(20000000/4000000.0)));
    RD5 = 0;
    _delay((unsigned long)((2)*(20000000/4000000.0)));
}

void LCD_Send(unsigned char data, unsigned char rs)
{
    RD7 = rs ? 1 : 0;
    RD6 = 0;
    LCD_4Bit(data);
    LCD_4Bit((unsigned char)(data << 4));
    _delay((unsigned long)((40)*(20000000/4000000.0)));
}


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

    RD7 = 0;
    RD6 = 0;
    RD5 = 0;

    _delay((unsigned long)((50)*(20000000/4000.0)));

    LCD_4Bit(0x30);
    _delay((unsigned long)((5)*(20000000/4000.0)));
    LCD_4Bit(0x30);
    _delay((unsigned long)((150)*(20000000/4000000.0)));
    LCD_4Bit(0x30);
    _delay((unsigned long)((150)*(20000000/4000000.0)));
    LCD_4Bit(0x20);
    _delay((unsigned long)((150)*(20000000/4000000.0)));

    LCD_Send(0x28, 0);
    LCD_Send(0x0C, 0);
    LCD_Send(0x01, 0);
    _delay((unsigned long)((2)*(20000000/4000.0)));
    LCD_Send(0x06, 0);

    LCD_Send(0x40, 0);
    for(i = 0; i < 64; i++)
        LCD_Send(symbol[i >> 3][i & 7], 1);

    LCD_XoaBuf();
}


void LCD_Xoa(void)
{
    LCD_Send(0x01, 0);
    _delay((unsigned long)((2)*(20000000/4000.0)));
    LCD_XoaBuf();
}


void LCD_Ky_Tu(unsigned char row, unsigned char col, unsigned char c)
{
    LCD_Send((unsigned char)(0x80 | (row ? 0x40 : 0x00) | col), 0);
    LCD_Send(c, 1);
}


void LCD_Chuoi(unsigned char row, unsigned char col, const char *s)
{
    LCD_Send((unsigned char)(0x80 | (row ? 0x40 : 0x00) | col), 0);
    while(*s)
    {
        LCD_Send((unsigned char)*s, 1);
        s++;
    }
}





void Quet_Cong_Nghe(unsigned char cham)
{
    unsigned char i, j;

    for(i = 0; i < 18; i++)
    {
        if(i < 16)
        {
            LCD_Ky_Tu(0, i, 0xFF);
            LCD_Ky_Tu(1, (unsigned char)(15 - i), 0xFF);
        }
        if(i >= 2)
        {
            LCD_Ky_Tu(0, (unsigned char)(i - 2), ' ');
            LCD_Ky_Tu(1, (unsigned char)(17 - i), ' ');
        }
        for(j = 0; j < cham; j++)
            _delay((unsigned long)((1)*(20000000/4000.0)));
    }
}
# 596 "newmain.c"
void Hieu_Ung_Khoi_Dong(void)
{
    unsigned char i, pc, stg, stg_cu, steps, cell, sub;


    Quet_Cong_Nghe(8);


    LCD_Chuoi(0, 3, "INSTALLING");
    for(i = 0; i < 3; i++)
    {
        LCD_Ky_Tu(0, (unsigned char)(13 + i), '.');
        _delay((unsigned long)((150)*(20000000/4000.0)));
    }
    _delay((unsigned long)((100)*(20000000/4000.0)));
    LCD_Chuoi(0, 0, "                ");


    stg_cu = 255;
    for(pc = 1; pc <= 100; pc++)
    {
        stg = (pc >= 100) ? 4 : (unsigned char)((pc - 1) / 25);
        if(stg != stg_cu)
        {
            stg_cu = stg;
            LCD_Chuoi(0, 0, KD_STAGE[stg]);
        }

        steps = (unsigned char)((unsigned int)pc * 3 / 5);
        if(steps > 0)
        {
            cell = (unsigned char)((steps - 1) / 5);
            sub = (unsigned char)((steps - 1) % 5 + 1);
            LCD_Ky_Tu(1, cell, (unsigned char)((sub >= 5) ? 0xFF : (3 + sub)));
        }

        LCD_Send(0xC0 | 12, 0);
        LCD_Send((unsigned char)((pc >= 100) ? '1' : ' '), 1);
        LCD_Send((unsigned char)((pc >= 10) ? ('0' + (pc / 10) % 10) : ' '), 1);
        LCD_Send((unsigned char)('0' + pc % 10), 1);
        LCD_Send('%', 1);

        if(pc < 100 && (pc % 3) == 0)
            LCD_Ky_Tu(0, 15, (unsigned char)(1 + ((pc / 3) & 1)));

        _delay((unsigned long)((22)*(20000000/4000.0)));
        if((pc % 25) == 0)
            _delay((unsigned long)((120)*(20000000/4000.0)));
    }
    LCD_Ky_Tu(0, 15, ' ');
    _delay((unsigned long)((150)*(20000000/4000.0)));


    RD1 = 1;
    _delay((unsigned long)((80)*(20000000/4000.0)));
    RD1 = 0;
    _delay((unsigned long)((60)*(20000000/4000.0)));
    RD1 = 1;
    _delay((unsigned long)((80)*(20000000/4000.0)));
    RD1 = 0;

    for(i = 0; i < 2; i++)
    {
        LCD_Send(0x08, 0);
        _delay((unsigned long)((110)*(20000000/4000.0)));
        LCD_Send(0x0C, 0);
        _delay((unsigned long)((150)*(20000000/4000.0)));
    }
    _delay((unsigned long)((150)*(20000000/4000.0)));
    LCD_Xoa();
}
# 677 "newmain.c"
void Hieu_Ung_Che_Do(unsigned char tu_dong)
{
    unsigned char i, c2, l, r, d1, d2;
    const char *t1;
    const char *t2;

    t1 = "SYSTEM MODE";
    if(tu_dong)
    {
        t2 = "AUTO MODE ON";
        c2 = 2;
    }
    else
    {
        t2 = "MANUAL MODE ON";
        c2 = 1;
    }

    Quet_Cong_Nghe(8);


    for(i = 0; t1[i]; i++)
    {
        LCD_Ky_Tu(0, (unsigned char)(2 + i), (unsigned char)t1[i]);
        if(tu_dong)
        {
            l = (unsigned char)(1 + (i & 1));
            r = (unsigned char)(1 + ((i + 1) & 1));
        }
        else
        {
            l = '>';
            r = '<';
        }
        LCD_Ky_Tu(0, 0, l);
        LCD_Ky_Tu(0, 15, r);
        _delay((unsigned long)((15)*(20000000/4000.0)));
    }


    for(i = 0; t2[i]; i++)
    {
        LCD_Ky_Tu(1, (unsigned char)(c2 + i), (unsigned char)t2[i]);
        _delay((unsigned long)((15)*(20000000/4000.0)));
    }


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
        LCD_Ky_Tu(1, 0, d1);
        LCD_Ky_Tu(1, 15, d2);
        _delay((unsigned long)((55)*(20000000/4000.0)));
    }

    LCD_Xoa();
}





void Chuyen_Che_Do(unsigned char m, unsigned char q)
{
    unsigned char cu_auto, moi_auto;

    if(m == che_do && q == 2)
        return;

    cu_auto = (che_do == 0) ? 1 : 0;
    moi_auto = (m == 0) ? 1 : 0;

    Dat_Che_Do(m, q);



    if(cu_auto != moi_auto)
        hu_cm = moi_auto ? 1 : 2;

    can_ve = 1;
}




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


void Dat_Giua(const char *s)
{
    unsigned char n = 0;

    while(s[n])
        n++;
    if(n > 16)
        n = 16;

    Dat_Chuoi((unsigned char)((16 - n) / 2), s);
}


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


void Dat_2So(unsigned char vt, unsigned char v)
{
    buf[vt] = (char)(v / 10 + '0');
    buf[vt + 1] = (char)(v % 10 + '0');
}


void Dat_Gio(unsigned char vt, unsigned int tong)
{
    unsigned int p, s;

    p = tong / 60;
    s = tong % 60;

    buf[vt] = (char)(p / 10 + '0');
    buf[vt + 1] = (char)(p % 10 + '0');
    buf[vt + 2] = ':';
    buf[vt + 3] = (char)(s / 10 + '0');
    buf[vt + 4] = (char)(s % 10 + '0');
}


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


void Dat_Bar(unsigned char vt, unsigned char cells, unsigned char steps)
{
    unsigned char i;

    for(i = 0; i < cells; i++)
    {
        if(steps >= 5)
        {
            buf[vt + i] = (char)0xFF;
            steps -= 5;
        }
        else if(steps > 0)
        {
            buf[vt + i] = (char)(3 + steps);
            steps = 0;
        }
        else
            buf[vt + i] = ' ';
    }
}


void LCD_InDong(unsigned char dong)
{
    unsigned char i;
    unsigned char kt = 255;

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


void Dong_Giua(unsigned char d, const char *s, char ic)
{
    Xoa_Buf();
    buf[0] = ic;
    buf[15] = ic;
    Dat_Giua(s);
    LCD_InDong(d);
}
# 939 "newmain.c"
unsigned char ds_io, ds_clk, ds_rst;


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

    TRISB &= (unsigned char)~0x34;
    DS_Dat(ds_clk, 0);
    DS_Dat(ds_rst, 1);
    _delay((unsigned long)((4)*(20000000/4000000.0)));

    for(i = 0; i < 8; i++)
    {
        DS_Dat(ds_io, lenh & 0x01);
        _delay((unsigned long)((2)*(20000000/4000000.0)));
        DS_Dat(ds_clk, 1);
        _delay((unsigned long)((2)*(20000000/4000000.0)));
        DS_Dat(ds_clk, 0);
        _delay((unsigned long)((2)*(20000000/4000000.0)));
        lenh >>= 1;
    }
}

void DS_Ket_Thuc(void)
{
    DS_Dat(ds_rst, 0);
    DS_Dat(ds_clk, 0);
    TRISB &= (unsigned char)~0x34;
    DS_Dat(ds_io, 0);
    _delay((unsigned long)((4)*(20000000/4000000.0)));
}

void DS_Ghi_Byte(unsigned char d)
{
    unsigned char i;

    TRISB &= (unsigned char)~ds_io;
    for(i = 0; i < 8; i++)
    {
        DS_Dat(ds_io, d & 0x01);
        _delay((unsigned long)((2)*(20000000/4000000.0)));
        DS_Dat(ds_clk, 1);
        _delay((unsigned long)((2)*(20000000/4000000.0)));
        DS_Dat(ds_clk, 0);
        _delay((unsigned long)((2)*(20000000/4000000.0)));
        d >>= 1;
    }
}


unsigned char DS_Doc_Byte(void)
{
    unsigned char i, d = 0;

    TRISB |= ds_io;
    _delay((unsigned long)((2)*(20000000/4000000.0)));
    for(i = 0; i < 8; i++)
    {
        if(PORTB & ds_io)
            d |= (unsigned char)(1 << i);
        DS_Dat(ds_clk, 1);
        _delay((unsigned long)((2)*(20000000/4000000.0)));
        DS_Dat(ds_clk, 0);
        _delay((unsigned long)((2)*(20000000/4000000.0)));
    }
    return d;
}


void DS_Ghi(unsigned char reg, unsigned char d)
{
    DS_Bat_Dau(reg);
    DS_Ghi_Byte(d);
    DS_Ket_Thuc();
}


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


void RTC_Doc(void)
{
    unsigned char s, m, h, d, mo, y;

    DS_Bat_Dau(0xBF);
    s = DS_Doc_Byte();
    m = DS_Doc_Byte();
    h = DS_Doc_Byte();
    d = DS_Doc_Byte();
    mo = DS_Doc_Byte();
    y = DS_Doc_Byte();
    y = DS_Doc_Byte();
    DS_Ket_Thuc();

    rtc_bad = ((s & 0x80) || (h & 0x80)) ? 1 : 0;
    rtc_s = Bcd2Bin(s & 0x7F);
    rtc_m = Bcd2Bin(m & 0x7F);
    rtc_h = Bcd2Bin(h & 0x3F);
    rtc_d = Bcd2Bin(d & 0x3F);
    rtc_mo = Bcd2Bin(mo & 0x1F);
    rtc_y = Bcd2Bin(y);


    rtc_ok = (!rtc_bad && rtc_s <= 59 && rtc_m <= 59 && rtc_h <= 23) ? 1 : 0;
    rtc_ngay_ok = (rtc_ok && rtc_d >= 1 && rtc_d <= 31 &&
                   rtc_mo >= 1 && rtc_mo <= 12 && rtc_y <= 99) ? 1 : 0;
}


void RTC_Ghi(unsigned char h, unsigned char m)
{
    DS_Ghi(0x8E, 0x00);
    DS_Ghi(0x84, Bin2Bcd(h));
    DS_Ghi(0x82, Bin2Bcd(m));
    DS_Ghi(0x80, 0x00);
}


void RTC_Ghi_Ngay(unsigned char d, unsigned char mo, unsigned char y)
{
    DS_Ghi(0x8E, 0x00);
    DS_Ghi(0x86, Bin2Bcd(d));
    DS_Ghi(0x88, Bin2Bcd(mo));
    DS_Ghi(0x8C, Bin2Bcd(y));
}

void RTC_Dat_Chan(unsigned char p)
{
    ds_io = DS_PERM[p][0];
    ds_clk = DS_PERM[p][1];
    ds_rst = DS_PERM[p][2];
}


unsigned char DS_Thu_Chan(void)
{
    unsigned char a, b;

    DS_Ghi(0x8E, 0x00);
    DS_Ghi(0xC4, 0xA5);
    a = DS_Doc_Ram(0xC5);
    DS_Ghi(0xC4, 0x5A);
    b = DS_Doc_Ram(0xC5);
    return (a == 0xA5 && b == 0x5A) ? 1 : 0;
}





void RTC_Init(void)
{
    unsigned char lan, p, found;

    RTC_Dat_Chan(0);
    TRISB &= (unsigned char)~0x34;
    PORTB &= (unsigned char)~0x34;

    found = 0;
    for(lan = 0; lan < 3 && !found; lan++)
    {
        if(lan)
            _delay((unsigned long)((20)*(20000000/4000.0)));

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

    if(!found)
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

        if(diff > 3 || dm > 1)
        {
            rtc_s = s0;
            rtc_m = m0;
            rtc_h = h0;
            rtc_d = d0;
            rtc_mo = mo0;
            rtc_y = y0;
            rtc_ngay_ok = ngay_cu;

            rtc_err++;
            if(rtc_err >= 5)
            {
                rtc_err = 0;
                RTC_Doc();
                rtc_s_cu = rtc_s;
            }
            return;
        }
        rtc_err = 0;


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
# 1255 "newmain.c"
unsigned char DHT_Cho(unsigned char muc)
{
    unsigned char t = 0;

    while((RA0 ? 1 : 0) != muc)
    {
        _delay((unsigned long)((2)*(20000000/4000000.0)));
        t++;
        if(t >= 60)
            return 0;
    }
    return 1;
}


unsigned char DHT_Doc(void)
{
    unsigned char b[5], i, j, d, ok;

    RA0 = 0;
    TRISA0 = 0;
    _delay((unsigned long)((20)*(20000000/4000.0)));

    do { GIE = 0; } while(GIE);
    TRISA0 = 1;

    ok = 0;
    if(DHT_Cho(0) && DHT_Cho(1) && DHT_Cho(0))
    {
        ok = 1;
        for(i = 0; i < 5 && ok; i++)
        {
            d = 0;
            for(j = 0; j < 8; j++)
            {
                if(!DHT_Cho(1))
                {
                    ok = 0;
                    break;
                }
                _delay((unsigned long)((40)*(20000000/4000000.0)));
                d <<= 1;
                if(RA0)
                    d |= 1;
                if(!DHT_Cho(0))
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


void Do_Nhiet_Do(void)
{
    if(DHT_Doc())
    {
        nhiet_do = dht_t;
        dht_ok = 1;
        dht_loi = 0;
        dem_nd = 30 - 1;
    }
    else
    {
        if(dht_loi < 250)
            dht_loi++;
        if(dht_loi >= 3)
        {
            dht_ok = 0;
            nhiet_do = 0;
        }
        dem_nd = 14;
    }
}




unsigned char Quet_Phim(void)
{
    if(RA1 == 0) return 'U';
    if(RA2 == 0) return 'D';
    if(RA3 == 0) return 'H';
    if(RA4 == 0) return 'R';
    if(RA5 == 0) return 'S';
    if(RE0 == 0) return 'M';

    return 0;
}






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
    if((unsigned int)(now - t_scan) < 4)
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
                    k_cur = k;
                    t0 = now;
                }
                else
                    st = 0;
            }
            else if((unsigned int)(now - t0) >= 12)
            {
                st = 2;
                t0 = now;
                lap = 0;
                return k_cur;
            }
            break;

        case 2:
            if(k == 0)
            {
                t0 = now;
                st = 3;
            }
            else if(k == k_cur && (k == 'U' || k == 'D'))
            {
                if(lap == 0)
                {
                    if((unsigned int)(now - t0) >= 400)
                    {
                        lap = 1;
                        t0 = now;
                        return k_cur;
                    }
                }
                else if((unsigned int)(now - t0) >= 96)
                {
                    t0 = now;
                    return k_cur;
                }
            }
            break;

        case 3:
            if(k)
                st = 2;
            else if((unsigned int)(now - t0) >= 12)
                st = 0;
            break;

        default:
            st = 0;
            break;
    }

    return 0;
}
# 1458 "newmain.c"
void PWM_Init(void)
{
    TRISC1 = 0;
    RC1 = 0;
    PR2 = 249;
    CCP2CON = 0x00;
    CCPR2L = 0;
    T2CON = 0x25;
}

void PWM_Set_Duty(unsigned char duty)
{
    unsigned int v;

    if(duty == 0)
    {
        CCP2CON = 0x00;
        RC1 = 0;
        return;
    }

    if(duty > 100)
        duty = 100;

    v = (unsigned int)duty * 10;

    CCPR2L = (unsigned char)(v >> 2);
    CCP2CON = (unsigned char)(0x0C | ((v & 0x03) << 4));
}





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






unsigned int Do_1_Lan(void)
{
    unsigned int t;

    TMR1ON = 0;
    TMR1H = 0;
    TMR1L = 0;

    RD3 = 1;
    _delay((unsigned long)((12)*(20000000/4000000.0)));
    RD3 = 0;

    TMR1ON = 1;
    while(RD2 == 0)
    {
        if(TMR1H >= 0x10)
        {
            TMR1ON = 0;
            return 999;
        }
    }

    TMR1ON = 0;
    TMR1H = 0;
    TMR1L = 0;
    TMR1ON = 1;

    while(RD2 == 1)
    {
        if(TMR1H >= 0x47)
        {
            TMR1ON = 0;
            return 999;
        }
    }

    TMR1ON = 0;

    t = ((unsigned int)TMR1H << 8) | TMR1L;
    t = t / 72;

    if(t < 2 || t > 250)
        return 999;

    return t;
}

unsigned int Do_Khoang_Cach(void)
{
    unsigned int a0, a1, a2, tmp;

    a0 = Do_1_Lan();
    _delay((unsigned long)((25)*(20000000/4000.0)));
    a1 = Do_1_Lan();
    _delay((unsigned long)((25)*(20000000/4000.0)));
    a2 = Do_1_Lan();


    if(a0 > a1) { tmp = a0; a0 = a1; a1 = tmp; }
    if(a1 > a2) { tmp = a1; a1 = a2; a2 = tmp; }
    if(a0 > a1) { tmp = a0; a0 = a1; a1 = tmp; }

    return a1;
}






unsigned char So_Muc(void)
{
    switch(man_hinh)
    {
        case 1: return 4;
        case 2: return 2;
        case 6: return 3;
        case 3: return 5;
        default: return 0;
    }
}


unsigned char Co_So(void)
{
    switch(man_hinh)
    {
        case 1: return 0;
        case 2: return 4;
        case 6: return 6;
        default: return 9;
    }
}


void Ve_Chinh(void)
{
    unsigned char t;


    Xoa_Buf();
    Dat_Ngay(0);
    Dat_Dong_Ho(11);
    LCD_InDong(0);


    Xoa_Buf();
    if(duty_hien_tai > 0)
    {
        spin += (duty_hien_tai > 60) ? 2 : 1;
        buf[0] = (char)(1 + ((spin >> 1) & 1));
    }
    else
        buf[0] = 1;

    Dat_So(1, duty_hien_tai, 3);
    buf[4] = '%';
    if(che_do == 0)
        buf[5] = 'A';
    else
        buf[5] = quat_on ? 'O' : 'F';

    if(!nd_en)
        Dat_Chuoi(6, "---");
    else
    {
        if((nhiet_do >= cfg[4]) && (bz_cnt & 1))
            buf[6] = '!';
        else
            buf[6] = 0;

        if(dht_ok)
        {
            t = (nhiet_do > 99) ? 99 : nhiet_do;
            Dat_So(7, t, 2);
        }
        else
            Dat_Chuoi(7, "--");
        buf[9] = (char)0xDF;
    }

    if(co_hen_gio)
    {
        buf[10] = 3;
        Dat_Gio(11, hen_gio);
    }
    else
    {
        if(khoang_cach >= 999)
            Dat_Chuoi(11, "---");
        else
            Dat_So(11, khoang_cach, 3);
        buf[14] = 'c';
        buf[15] = 'm';
    }

    LCD_InDong(1);
}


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
            if(man_hinh == 2 && che_do == idx)
                buf[9] = '*';

            if(man_hinh == 6)
            {
                st = (idx == 0) ? quat_on : ((idx == 1) ? cb_kc_on : cb_nd_on);
                Dat_Chuoi(7, st ? "ON" : "OFF");
            }
        }

        if(r == 0)
            Dat_Dong_Ho(11);
        else if(co_hen_gio)
        {
            buf[10] = 3;
            Dat_Gio(11, hen_gio);
        }

        LCD_InDong(r);
    }
}


void Ve_Nhap(void)
{
    unsigned int mn, mx, v;
    unsigned char col;

    if(dich == 2 || dich == 6)
    {
        Xoa_Buf();
        Dat_Chuoi(0, (dich == 2) ? "HEN GIO" : "DONG HO");
        Dat_Gio(9, nhap_val);
        LCD_InDong(0);

        Xoa_Buf();
        col = (tg_pos < 2) ? tg_pos : (unsigned char)(tg_pos + 1);
        buf[9 + col] = '_';
        LCD_InDong(1);
        return;
    }

    if(dich == 7)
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

        Xoa_Buf();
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

    if(dich == 1)
        buf[3] = '%';
    else if(dich == 5)
        Dat_Chuoi(3, "cm");
    else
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


void Ve_MatKhau(void)
{
    unsigned char i;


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


    Dong_Giua(0, "NHAP MAT KHAU", ' ');

    Xoa_Buf();
    buf[3] = '[';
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


void Ve_ThongBao(void)
{
    unsigned char ic;

    ic = (unsigned char)(1 + (tb_cnt & 1));

    switch(tb_loai)
    {
        case 1:
        case 2:
            Dong_Giua(0, "CAM UNG TAY:", (char)ic);
            Dong_Giua(1, (tb_loai == 1) ? "DA BAT QUAT" : "DA TAT QUAT", ' ');
            break;

        case 3:
        case 4:
            Xoa_Buf();
            buf[0] = 0;
            Dat_Chuoi(2, "NHIET DO");
            Dat_So(10, nhiet_do, 3);
            buf[13] = (char)0xDF;
            buf[14] = 'C';
            LCD_InDong(0);

            Xoa_Buf();
            Dat_Chuoi(0, (tb_loai == 3) ? "QUAT TU DONG BAT"
                                                    : "QUAT TU DONG TAT");
            LCD_InDong(1);
            break;

        case 6:
            Dong_Giua(0, "HET GIO HEN", (char)ic);
            Dong_Giua(1, "QUAT DA TAT", ' ');
            break;

        case 7:
            Dong_Giua(0, "CO NGUOI LAI GAN", ' ');

            Xoa_Buf();
            if(tb_cnt & 1)
            {
                buf[0] = '!';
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


    if(man_hinh != 4 && man_hinh != 5)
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
        case 0: Ve_Chinh(); break;
        case 1:
        case 2:
        case 6:
        case 3: Ve_Danh_Sach(); break;
        case 4: Ve_Nhap(); break;
        case 5: Ve_MatKhau(); break;
        default: man_hinh = 0; break;
    }
}






unsigned char Ngay_Max(unsigned char mo, unsigned char y)
{
    if(mo == 2)
        return (y & 3) ? 28 : 29;
    if(mo == 4 || mo == 6 || mo == 9 || mo == 11)
        return 30;
    return 31;
}




void Dieu_Chinh(unsigned char tang, unsigned char nho)
{
    unsigned int mn, mx, bc, lim;
    unsigned char n;

    if(dich == 7)
    {
        if(tg_pos == 0)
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
        else if(tg_pos == 1)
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
        else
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

        n = Ngay_Max(nhap_mo, nhap_y);
        if(nhap_d > n)
            nhap_d = n;
        return;
    }

    if(dich == 2 || dich == 6)
    {
        bc = buoc_gio[tg_pos];
        lim = (dich == 2) ? 6000 : 1440;

        if(tang)
        {
            nhap_val += bc;
            if(nhap_val >= lim)
                nhap_val -= lim;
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


void Vao_Nhap(unsigned char d, unsigned char cha)
{
    dich = d;
    man_cha = cha;
    tg_pos = 0;

    if(d == 2)
        nhap_val = co_hen_gio ? hen_gio : 0;
    else if(d == 6)
        nhap_val = rtc_ok ? ((unsigned int)rtc_h * 60 + rtc_m) : 0;
    else if(d == 7)
    {
        if(rtc_ngay_ok)
        {
            nhap_d = rtc_d;
            nhap_mo = rtc_mo;
            nhap_y = rtc_y;
        }
        else
        {
            nhap_d = 1;
            nhap_mo = 1;
            nhap_y = 26;
        }
    }
    else
        nhap_val = cfg[d];

    man_hinh = 4;
}


void Ap_Dung(void)
{
    unsigned char n;

    if(dich == 2)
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

                T_cho = 0;
            }
            hen_gio = nhap_val;
            co_hen_gio = 1;
        }
    }
    else if(dich == 6)
    {
        if(nhap_val > 1439) nhap_val = 1439;
        RTC_Ghi((unsigned char)(nhap_val / 60), (unsigned char)(nhap_val % 60));
        RTC_Doc();
        rtc_s_cu = rtc_s;
        rtc_err = 0;
    }
    else if(dich == 7)
    {
        n = Ngay_Max(nhap_mo, nhap_y);
        if(nhap_d > n)
            nhap_d = n;
        RTC_Ghi_Ngay(nhap_d, nhap_mo, nhap_y);
        RTC_Doc();
        rtc_s_cu = rtc_s;
        rtc_err = 0;
    }
    else
    {
        if(nhap_val < CF_MIN[dich]) nhap_val = CF_MIN[dich];
        if(nhap_val > CF_MAX[dich]) nhap_val = CF_MAX[dich];
        cfg[dich] = (unsigned char)nhap_val;

        if(dich == 1)
            Dieu_Khien_Quat();
    }
}


void Chon_Muc(unsigned char idx)
{
    switch(man_hinh)
    {
        case 1:
            switch(idx)
            {
                case 0:
                    man_hinh = 2;
                    con_tro = che_do;
                    break;
                case 1: Vao_Nhap(1, 1); break;
                case 2: Vao_Nhap(2, 1); break;
                case 3:
                    man_hinh = 5;
                    mk_len = 0;
                    mk_cur = 0;
                    mk_loi = 0;
                    break;
                default: break;
            }
            break;

        case 2:
            Chuyen_Che_Do(idx, 2);
            if(idx == 1)
            {
                man_hinh = 6;
                con_tro = 0;
            }
            break;

        case 6:
            if(idx == 0)
                quat_on = quat_on ? 0 : 1;
            else if(idx == 1)
                cb_kc_on = cb_kc_on ? 0 : 1;
            else
                cb_nd_on = cb_nd_on ? 0 : 1;
            Cam_Bien_Dong_Bo();
            Dieu_Khien_Quat();
            break;

        case 3:
            if(idx <= 2)
                Vao_Nhap((unsigned char)(3 + idx), 3);
            else if(idx == 3)
                Vao_Nhap(6, 3);
            else
                Vao_Nhap(7, 3);
            break;

        default:
            break;
    }
}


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

    if(dung)
    {
        mk_sai = 0;
        mk_loi = 0;
        man_hinh = 3;
        con_tro = 0;
    }
    else
    {
        bz_mk = 12;

        mk_sai++;
        if(mk_sai >= 3)
        {
            mk_sai = 0;
            mk_loi = 0;
            mk_khoa = 30;
        }
        else
        {
            mk_loi = 15;
        }
    }
}

void Xu_Ly_Phim(unsigned char k)
{
    unsigned char n;


    if(k == 'H')
    {
        man_hinh = 0;
        mk_len = 0;
        mk_cur = 0;
        mk_loi = 0;
        can_ve = 1;
        return;
    }


    if(k == 'M')
    {
        man_hinh = 1;
        con_tro = 0;
        mk_len = 0;
        mk_cur = 0;
        mk_loi = 0;
        can_ve = 1;
        return;
    }

    switch(man_hinh)
    {

        case 0:
            if(k == 'U' && che_do == 1)
            {
                if(cfg[1] >= 90) cfg[1] = 100;
                else cfg[1] += 10;
                Dieu_Khien_Quat();
            }
            else if(k == 'D' && che_do == 1)
            {
                if(cfg[1] >= 20) cfg[1] -= 10;
                else cfg[1] = 10;
                Dieu_Khien_Quat();
            }
            else if(k == 'R')
            {
                if(che_do == 0)
                    Chuyen_Che_Do(1, 1);
                else if(quat_on)
                    Chuyen_Che_Do(1, 0);
                else
                    Chuyen_Che_Do(0, 2);
            }
            break;


        case 1:
        case 2:
        case 6:
        case 3:
            n = So_Muc();

            if(k == 'D')
            {
                con_tro++;
                if(con_tro >= n) con_tro = 0;
            }
            else if(k == 'U')
            {
                if(con_tro == 0) con_tro = n - 1;
                else con_tro--;
            }
            else if(k == 'S')
            {
                Chon_Muc(con_tro);
            }
            break;


        case 5:
            if(mk_khoa == 0)
            {
                if(k == 'U')
                {
                    if(mk_cur >= 9) mk_cur = 0;
                    else mk_cur++;
                    mk_loi = 0;
                }
                else if(k == 'D')
                {
                    if(mk_cur == 0) mk_cur = 9;
                    else mk_cur--;
                    mk_loi = 0;
                }
                else if(k == 'S')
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
                else if(k == 'R')
                {
                    if(mk_len > 0)
                    {
                        mk_len--;
                        mk_cur = (unsigned char)(mk_buf[mk_len] - '0');
                    }
                }
            }
            break;


        case 4:
            if(k == 'S')
            {
                Ap_Dung();
                if(dich == 2)
                    man_hinh = 0;
                else
                    man_hinh = man_cha;
            }
            else if(k == 'U')
            {
                Dieu_Chinh(1, 0);
            }
            else if(k == 'D')
            {
                Dieu_Chinh(0, 0);
            }
            else if(k == 'R')
            {
                if(dich == 2 || dich == 6)
                {
                    if(tg_pos >= 3) tg_pos = 0;
                    else tg_pos++;
                }
                else if(dich == 7)
                {
                    if(tg_pos >= 2) tg_pos = 0;
                    else tg_pos++;
                }
                else
                    Dieu_Chinh(1, 1);
            }
            break;

        default:
            man_hinh = 0;
            break;
    }

    can_ve = 1;
}
# 2405 "newmain.c"
void Dieu_Khien_Quat(void)
{
    unsigned char duty = 0, out, cu;
    int d;

    if(che_do == 1)
    {
        duty = quat_on ? cfg[1] : 0;
        quat_tu_dong = 0;
        auto_ep = 0;
    }
    else
    {
        cu = quat_tu_dong;

        if(nhiet_do >= cfg[3])
        {
            if(!quat_tu_dong)
            {
                quat_tu_dong = 1;
                if(tb_im == 0)
                    Bao(3);
            }
        }
        else if((int)nhiet_do < (int)cfg[3] - 1)
        {
            if(quat_tu_dong)
            {
                quat_tu_dong = 0;
                if(tb_im == 0)
                    Bao(4);
            }
        }

        if(quat_tu_dong != cu)
            auto_ep = 0;

        if(auto_ep == 2)
            duty = 0;
        else if(quat_tu_dong)
        {

            d = 40 + ((int)nhiet_do - (int)cfg[3]) * 6;
            if(d < 40) d = 40;
            if(d > 100) d = 100;
            duty = (unsigned char)d;
        }
        else if(auto_ep == 1)
            duty = cfg[1];
    }



    if(duty == 0)
        quat_kick = 0;
    else if(duty_hien_tai == 0 && duty < 70)
        quat_kick = 3;

    duty_hien_tai = duty;

    out = PWM_Map(duty);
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







void Doi_Quat(void)
{
    if(che_do != 0)
        return;

    if(duty_hien_tai > 0)
    {
        auto_ep = 2;
        Bao(2);
    }
    else
    {
        auto_ep = 1;
        if(cfg[1] < 10)
            cfg[1] = 100;
        Bao(1);
    }

    Dieu_Khien_Quat();
}
# 2513 "newmain.c"
void Xet_Nguoi_Gan(void)
{
    if(khoang_cach < cfg[5])
    {
        if(!kc_vp)
        {
            kc_vp = 1;
            bz_kc = 30;
            Bao(7);
            tb_cnt = 30;
        }
    }
    else if(khoang_cach >= (unsigned int)cfg[5] + 2)
    {
        kc_vp = 0;
    }
}







void Canh_Bao(void)
{
    unsigned char cb = 0;

    if(nd_en && nhiet_do >= cfg[4])
        cb = 1;

    if(bz_hen > 0)
    {
        bz_hen--;
        cb = 1;
    }

    if(bz_kc > 0)
    {
        bz_kc--;
        cb = 1;
    }

    bz_cnt++;
    if(bz_cnt >= 5)
        bz_cnt = 0;

    if(bz_mk > 0)
    {
        bz_mk--;
        RD1 = 1;
    }
    else
        RD1 = (cb && bz_cnt < 2) ? 1 : 0;
}





void Den_Canh_Bao(void)
{
    RC3 = (nd_en && nhiet_do >= cfg[4]) ? 1 : 0;
    RC0 = kc_vp ? 1 : 0;
}




void Tick_1s(void)
{

    if(mk_khoa > 0)
    {
        mk_khoa--;
        if(man_hinh == 5)
            can_ve = 1;
    }

    if(co_hen_gio)
    {
        if(hen_gio > 0)
            hen_gio--;

        if(hen_gio == 0)
        {
            co_hen_gio = 0;
            Dat_Che_Do(1, 0);
            bz_hen = 30;
            Bao(6);
        }
        else if(hen_gio <= 3)
        {
            bz_hen = 3;
            can_ve = 1;
        }
    }
}




void main(void)
{
    unsigned char k, i;

    OPTION_REG = 0x05;
    ADCON1 = 0x06;
    ADCON0 = 0x00;

    TRISA = 0x3F;
    TRISB = 0x03;
    TRISC = 0x00;
    TRISD = 0x04;
    TRISE = 0x01;

    PORTA = 0;
    PORTB = 0;
    PORTC = 0x04;
    PORTD = 0;
    PORTE = 0;

    T1CON = 0x20;


    for(i = 0; i < 6; i++)
        cfg[i] = CF_MD[i];
    khoang_cach = 999;
    che_do = 0;
    quat_on = 0;
    cb_kc_on = 1;
    cb_nd_on = 1;
    kc_en = 1;
    nd_en = 1;
    kc_vp = 0;
    tb_im = 0;
    man_hinh = 1;
    man_cha = 0;
    can_ve = 1;

    PWM_Init();
    LCD_Init();

    TMR2IF = 0;
    TMR2IE = 1;
    PEIE = 1;
    GIE = 1;


    Hieu_Ung_Khoi_Dong();

    RTC_Init();


    Do_Nhiet_Do();
    khoang_cach = Do_Khoang_Cach();
    dem_kc = 30 / 2;
    Dieu_Khien_Quat();

    flag_100ms = 0;
    T_cho = 0;
    co_ngat = 0;
    tb_cnt = 0;
    t_vay = ms;

    Xet_Nguoi_Gan();
    Den_Canh_Bao();

    man_hinh = 0;
    con_tro = 0;
    can_ve = 1;

    while(1)
    {

        k = Doc_Phim();
        if(k)
        {

            if(tb_cnt > 0 && man_hinh != 4 && man_hinh != 5)
            {
                tb_cnt = 0;
                can_ve = 1;
            }
            else
                Xu_Ly_Phim(k);
        }


        if(hu_cm)
        {
            Hieu_Ung_Che_Do(hu_cm == 1);
            hu_cm = 0;
            flag_100ms = 0;
            co_ngat = 0;
            t_vay = ms;
            can_ve = 1;
            LCD_Ve();
        }


        if(co_ngat)
        {
            co_ngat = 0;
            if(che_do == 0 && (unsigned int)(ms - t_vay) >= 800)
            {
                t_vay = ms;
                Doi_Quat();
            }
        }


        if(flag_100ms)
        {
            flag_100ms = 0;

            if(tb_im > 0)
                tb_im--;


            if(nd_en)
            {
                if(dem_nd > 0)
                    dem_nd--;
                else
                    Do_Nhiet_Do();
            }


            if(kc_en)
            {
                if(dem_kc > 0)
                    dem_kc--;
                else
                {
                    dem_kc = 30 - 1;
                    khoang_cach = Do_Khoang_Cach();
                    Xet_Nguoi_Gan();
                }
            }

            RTC_Cap_Nhat();

            Dieu_Khien_Quat();
            Canh_Bao();
            Den_Canh_Bao();

            if(tb_cnt > 0)
            {
                tb_cnt--;
                can_ve = 1;
            }

            if(mk_loi > 0)
            {
                mk_loi--;
                can_ve = 1;
            }


            if(man_hinh != 4 && man_hinh != 5)
                can_ve = 1;
        }


        while(T_cho > 0)
        {
            T_cho--;
            Tick_1s();

            if(man_hinh != 4 && man_hinh != 5)
                can_ve = 1;
        }


        if(can_ve)
        {
            can_ve = 0;
            LCD_Ve();
        }
    }
}
