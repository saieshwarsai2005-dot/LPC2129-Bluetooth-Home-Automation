#include<lpc21xx.h>

void uart0_init(unsigned int baud)
{
    unsigned int PCLK=15000000,result;
    if(VPBDIV==0X00)
    {
        PCLK=15000000;
    }
    else if(VPBDIV==0X01)
    {
        PCLK=60000000;
    }
    else if(VPBDIV==0X02)
    {
        PCLK=30000000;
    }
    result=PCLK/(16*baud);

    PINSEL0|=0X05;
    U0LCR=0X83;
    U0DLL=(result&0xff);
    U0DLM=(((result>>8)&0xff));
    U0LCR=0X03;
}

void uart0_tx(unsigned char data)
{
    U0THR=data;
    while(((U0LSR>>5)&1)==0);
}

unsigned char uart0_rx()
{
    while((U0LSR&1)==0);
    return U0RBR;
}

void uart0_string(char *str)
{
    while(*str!=0)
    {
        uart0_tx(*str);
        str++;
    }
}

//****************************************************************//
// PART 1 & PART 2 COMBINED
//****************************************************************//

#define BULB     (1<<17)
#define FAN      (1<<18)
#define MODE_LED (1<<19)

#define sw1      (IOPIN0&(1<<14))
#define sw2      (IOPIN0&(1<<15))
#define sw3      (IOPIN0&(1<<16))

int main()
{
    unsigned char cmd;
    unsigned char mode=0;
    unsigned char b_flag=0;
    unsigned char f_flag=0;

    IODIR0|=BULB|FAN|MODE_LED;
    IODIR0&=~((1<<14)|(1<<15)|(1<<16));
    IOSET0=BULB|FAN|MODE_LED;

    uart0_init(9600);

    while(1)
    {
        if(sw3==0)
        {
            mode=!mode;
            if(mode==1)
            {
                IOCLR0=MODE_LED;
                uart0_string("MANUAL MODE \r\n");
            }
            else
            {
                IOSET0=MODE_LED;
                uart0_string("BLUETOOTH MODE \r\n");
            }
            while(sw3==0);
        }

        if(mode==0)
        {
            if((U0LSR&1)==1)
            {
                cmd=U0RBR;
                switch(cmd)
                {
                    case('a'):
                        IOCLR0=BULB;
                        b_flag=1;
                        uart0_string("BULB ON \r\n");
                        break;
                    case('b'):
                        IOSET0=BULB;
                        b_flag=0;
                        uart0_string("BULB OFF \r\n");
                        break;
                    case('c'):
                        IOCLR0=FAN;
                        f_flag=1;
                        uart0_string("FAN ON \r\n");
                        break;
                    case('d'):
                        IOSET0=FAN;
                        f_flag=0;
                        uart0_string("FAN OFF \r\n");
                        break;
                    case('e'):
                        IOCLR0=BULB|FAN;
                        b_flag=1;
                        f_flag=1;
                        uart0_string("BULB ON,FAN ON \r\n");
                        break;
                    case('f'):
                        IOSET0=BULB|FAN;
                        b_flag=0;
                        f_flag=0;
                        uart0_string("BULB OFF,FAN OFF \r\n");
                        break;
                }
            }
        }
        else
        {
            if(sw2==0)
            {
                b_flag=!b_flag;
                if(b_flag==1)
                {
                    IOCLR0=BULB;
                    uart0_string("BULB ON \r\n");
                }
                else
                {
                    IOSET0=BULB;
                    uart0_string("BULB OFF \r\n");
                }
                while(sw2==0);
            }

            if(sw1==0)
            {
                f_flag=!f_flag;
                if(f_flag==1)
                {
                    IOCLR0=FAN;
                    uart0_string("FAN ON \r\n");
                }
                else
                {
                    IOSET0=FAN;
                    uart0_string("FAN OFF \r\n");
                }
                while(sw1==0);
            }
        }
    }
}

