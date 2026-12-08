
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <oslib/oslib.h>

PSP_MODULE_INFO("NEVS_Store", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

typedef struct {
    char name[64];
    char type[16]; 
} AppInfo;

AppInfo apps[50]; 
int appCount = 0;
int scrollOffset = 0;

// Переменные для меню сохранения
int showSaveMenu = 0; 
int saveOption = 0; 

void loadApps() {
    FILE* fp = fopen("ms0:/PSP/GAME/NEVS_Store/apps.txt", "r");
    if (fp == NULL) {
        strcpy(apps[0].name, "GTA San Andreas"); strcpy(apps[0].type, "ISO");
        strcpy(apps[1].name, "Happy Wheels");    strcpy(apps[1].type, "HOMEBREW");
        strcpy(apps[2].name, "GTA LCS");         strcpy(apps[2].type, "CSO");
        appCount = 3;
        return;
    }
    
    appCount = 0;
    while (fscanf(fp, "%63s %15s", apps[appCount].name, apps[appCount].type) == 2 && appCount < 50) {
        appCount++;
    }
    fclose(fp);
}

int main() {
    pspDebugScreenInit();
    oslInit(0);
    oslInitGfx(OSL_PF_8888, 1);
    oslInitConsole();
    
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    loadApps();

    int selected = 0;
    SceCtrlData pad;
    int running = 1;
    float pulse = 0.0f; 

    while (running) {
        sceCtrlReadBufferPositive(&pad, 1);
        
        if (!showSaveMenu) {
            if (pad.Buttons & PSP_CTRL_UP) {
                selected--;
                if (selected < 0) {
                    selected = appCount - 1;
                    scrollOffset = (appCount > 5) ? appCount - 5 : 0;
                } else if (selected < scrollOffset) {
                    scrollOffset--;
                }
                sceKernelDelayThread(150000); 
            }
            if (pad.Buttons & PSP_CTRL_DOWN) {
                selected++;
                if (selected >= appCount) {
                    selected = 0;
                    scrollOffset = 0;
                } else if (selected >= scrollOffset + 5) {
                    scrollOffset++;
                }
                sceKernelDelayThread(150000);
            }
            if (pad.Buttons & PSP_CTRL_CROSS) {
                showSaveMenu = 1; 
                saveOption = 0;   
                sceKernelDelayThread(200000);
            }
            if (pad.Buttons & PSP_CTRL_HOME) {
                running = 0; 
            }
        } else {
            if (pad.Buttons & PSP_CTRL_UP) {
                saveOption--;
                if (saveOption < 0) saveOption = 1;
                sceKernelDelayThread(150000);
            }
            if (pad.Buttons & PSP_CTRL_DOWN) {
                saveOption++;
                if (saveOption > 1) saveOption = 0;
                sceKernelDelayThread(150000);
            }
            if (pad.Buttons & PSP_CTRL_CROSS) {
                showSaveMenu = 0; 
                sceKernelDelayThread(200000);
            }
            if (pad.Buttons & PSP_CTRL_CIRCLE) {
                showSaveMenu = 0; 
                sceKernelDelayThread(200000);
            }
        }

        oslStartDrawing();
        
        for (int i = 0; i < 272; i++) {
            oslDrawLine(0, i, 480, i, RGBA(10, 20, 40 - (i / 15), 255));
        }
        
        oslDrawFillRect(0, 0, 480, 50, RGBA(25, 40, 70, 255));
        oslDrawLine(0, 50, 480, 50, RGBA(80, 150, 255, 255)); 
        
        pulse += 0.05f;
        oslDrawString(180, 15, "NEVS Store"); 
        
        int visibleItems = 5; 
        for (int i = 0; i < visibleItems; i++) {
            int index = i + scrollOffset; 
            if (index >= appCount) break; 
            int y = 65 + (i * 35); 
            
            if (index == selected && !showSaveMenu) {
                oslDrawFillRect(15, y - 5, 450, 30, RGBA(40, 80, 150, 255)); 
                oslDrawRect(15, y - 5, 450, 30, RGBA(150, 200, 255, 255)); 
            } else {
                oslDrawFillRect(15,y - 5, 450, 30, RGBA(20, 30, 50, 255)); 
            }
            
            char numStr[8];
            sprintf(numStr, "%d.", index + 1);
            oslDrawString(20, y, numStr); 
            oslDrawString(40, y, apps[index].name);
            
            if (strcmp(apps[index].type, "ISO") == 0) {
                oslDrawString(420, y, "(ISO)");
            } else if (strcmp(apps[index].type, "CSO") == 0) {
                oslDrawString(420, y, "(CSO)");
            } else {
                oslDrawString(380, y, "(HOMEBREW)");
            }
            oslDrawLine(15, y + 30, 465, y + 30, RGBA(60, 80, 120, 100)); 
        }
        
        if (appCount > visibleItems && !showSaveMenu) {
            int barHeight = 200;
            int barY = 65;
            int thumbHeight = barHeight / appCount;
            int thumbY = barY + (barHeight * scrollOffset) / appCount;
            oslDrawFillRect(465, barY, 5, barHeight, RGBA(50, 50, 50, 255));
            oslDrawFillRect(465, thumbY, 5, thumbHeight, RGBA(100, 150, 255, 255));
        }
        
        oslDrawFillRect(0, 250, 480, 22, RGBA(15, 15, 15, 255));
        oslDrawString(40, 253, "UP/DOWN: Vybor | X: Skachat | HOME: Vyhod");

        if (showSaveMenu) {
            oslDrawFillRect(0, 0, 480, 272, RGBA(0, 0, 0, 180)); 
            oslDrawFillRect(100, 80, 280, 100, RGBA(30, 40, 60, 255));
            oslDrawRect(100, 80, 280, 100, RGBA(100, 150, 255, 255));
            oslDrawString(140, 90, "Kuda sohranit'?"); 
            
            if (saveOption == 0) {
                oslDrawFillRect(120, 115, 240, 25, RGBA(50, 100, 200, 255));
            } else {
                oslDrawFillRect(120, 115, 240, 25, RGBA(20, 30, 50, 255));
            }
            oslDrawString(130, 120, "Papka ISO");
            
            if (saveOption == 1) {
                oslDrawFillRect(120, 145, 240, 25, RGBA(50, 100, 200, 255));
            } else {
                oslDrawFillRect(120, 145, 240, 25, RGBA(20, 30, 50, 255));
            }
            oslDrawString(130, 150, "Papka PSP/GAME");
            
            oslDrawString(120, 175, "X: OK  O: Otmena");
        }
        
        oslEndDrawing();
        oslSyncFrame(); 
    }

    oslEndGfx();
    oslQuit();
    sceKernelExitGame();
    return 0;
}
