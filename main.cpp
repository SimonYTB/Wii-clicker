#include <grrlib.h>
#include <wiiuse/wpad.h>
#include <stdio.h>
#include <ogc/video.h>
#include <ogc/system.h>
#include <ogc/console.h>
#include <cstdlib>
#include <ctime>

int coins=0;
int cpc=1;
float boost=1.0;
int cpcUpgrade=50;
int rebirthCost=500;
float addToCoins=0;
int boxCost=5000;

int oldCoins = -1;
int oldCpc = -1;
float oldBoost= -1.0;
int oldRebirthCost=-1;
int oldCpcUpgrade=-1;
int oldBoxCost=-1;


int main(int argc, char **argv){

    WPAD_Init();
    GRRLIB_Init();
    VIDEO_Init();
    srand(time(NULL));

    GXRModeObj *rmode = VIDEO_GetPreferredMode(NULL);

    void *xfb = MEM_K0_TO_K1(SYS_AllocateFramebuffer(rmode));

    console_init(
        xfb,
        20, 20,
        rmode->fbWidth,
        rmode->xfbHeight,
        rmode->fbWidth * VI_DISPLAY_PIX_SZ
    ); 

    VIDEO_Configure(rmode);
    VIDEO_SetNextFramebuffer(xfb);
    VIDEO_SetBlack(FALSE);
    VIDEO_Flush();
    VIDEO_WaitVSync();


    while (1)
    {
        WPAD_ScanPads();

        if (WPAD_ButtonsDown(0) & WPAD_BUTTON_HOME)
        {
            SYS_ResetSystem(SYS_RETURNTOMENU, 0, 0);
        }

        if(WPAD_ButtonsDown(0) & WPAD_BUTTON_A){
            addToCoins=cpc*boost;
            coins=coins+addToCoins;
        }
        else if(coins >=cpcUpgrade && (WPAD_ButtonsDown(0) & WPAD_BUTTON_B)){
            coins=coins-cpcUpgrade;
            cpcUpgrade=cpcUpgrade*2;
            cpc++;
        }

        if(WPAD_ButtonsHeld(0) & WPAD_BUTTON_1 && coins >= rebirthCost){
            boost=boost+0.1;
            coins=0;
            rebirthCost=rebirthCost*2;
        }

        if(WPAD_ButtonsHeld(0) & WPAD_BUTTON_2 && coins >= boxCost){
            int number= rand() % 10;
            coins=coins-boxCost;
            boxCost=boxCost*2;

            if (number==1 || number==2 || number==3){
                boost=boost*4;
                printf("Boost X 4");
            }

            else if (number==4 || number==5 || number==6)
            {
                cpc=cpc*3;
                printf("cpc X 3");
            }
            
            else{
                coins=coins+10000;
                printf("coins + 10000");
            }
            
        }
            
        if (coins != oldCoins || cpc != oldCpc || boost !=oldBoost || cpcUpgrade != oldCpcUpgrade || rebirthCost != oldRebirthCost || boxCost != oldBoxCost)
        {
        printf("\x1b[2J\x1b[H");

        printf("=== WII CLICKER ===\n\n");
        printf("Coin : %d\n", coins); 
        printf("Coins per click : %d\n", cpc);
        printf("for upgrade cpc : %d\n", cpcUpgrade);
        printf("boost : %f\n", boost);
        printf("for rebirth (upgrade boost) : %d\n", rebirthCost);
        printf("for a mystery box : %d\n", boxCost);
        printf("\n\n");

        printf("=== COMMANDS ===\n\n");
        printf("A to click\n");
        printf("B to upgrade cpc\n");
        printf("1 for a rebirth\n");
        printf("2 for a mystery box\n");

        oldCoins = coins;
        oldCpc = cpc;
        oldBoost=boost;
        oldCpcUpgrade=cpcUpgrade;
        oldRebirthCost=rebirthCost;
        oldBoxCost=boxCost;

        }    
    }

    return 0;
}

    


