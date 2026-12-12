#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <stdio.h>
#include <string.h>

PSP_MODULE_INFO("NEVS_Store", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

#define BUF_WIDTH 512
#define SCR_WIDTH 480
#define SCR_HEIGHT 272

static unsigned int __attribute__((aligned(16))) list[262144];

typedef struct { char name[64]; char type[16]; } AppInfo;
AppInfo apps[50]; 
int appCount = 0;

void loadApps() {
    FILE* fp = fopen("ms0:/PSP/GAME/NEVS_Store/apps.txt", "r");
    if (fp == NULL) {
        strcpy(apps[0].name, "GTA"); strcpy(apps[0].type, "ISO");
        strcpy(apps[1].name, "Cuphead"); strcpy(apps[1].type, "HOMEBREW");
        appCount = 2;
        return;
    }
    appCount = 0;
    while (fscanf(fp, "%63s %15s", apps[appCount].name, apps[appCount].type) == 2 && appCount < 50) {
        appCount++;
    }
    fclose(fp);
}

void drawRect(int x, int y, int w, int h, unsigned int color) {
    struct Vertex { unsigned short u, v; unsigned int color; short x, y, z; } *v = (struct Vertex*)sceGuGetMemory(2 * sizeof(struct Vertex));
    v[0].color = color; v[0].x = x; v[0].y = y; v[0].z = 0;
    v[1].color = color; v[1].x = x + w; v[1].y = y + h; v[1].z = 0;
    sceGuDrawArray(GU_SPRITES, GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, 2, 0, v);
}

int main() {
    pspDebugScreenInit();
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    sceGuInit();
    sceGuStart(GU_DIRECT, list);
    sceGuDrawBuffer(GU_PSM_8888, (void*)0, BUF_WIDTH);
    sceGuDispBuffer(SCR_WIDTH, SCR_HEIGHT, (void*)0x88000, BUF_WIDTH);
    sceGuOffset(2048 - (SCR_WIDTH / 2), 2048 - (SCR_HEIGHT / 2));
    sceGuViewport(2048, 2048, SCR_WIDTH, SCR_HEIGHT);
    sceGuScissor(0, 0, SCR_WIDTH, SCR_HEIGHT);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuEnable(GU_BLEND);
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    sceGuFinish();
    sceGuSync(0, 0);
    sceDisplayWaitVblankStart();
    sceGuDisplay(1);

    loadApps();
    int selected = 0;
    SceCtrlData pad;

    while (1) {
        sceCtrlReadBufferPositive(&pad, 1);
        
        if (pad.Buttons & PSP_CTRL_UP) {
            selected--; if (selected < 0) selected = appCount - 1;
            sceKernelDelayThread(150000);
        }
        if (pad.Buttons & PSP_CTRL_DOWN) {
            selected++; if (selected >= appCount) selected = 0;
            sceKernelDelayThread(150000);
        }
        if (pad.Buttons & PSP_CTRL_HOME) break;

        sceGuStart(GU_DIRECT, list);
        sceGuClearColor(0xff101828); 
        sceGuClear(GU_COLOR_BUFFER_BIT);

        drawRect(0, 0, 480, 50, 0xff1e325a); // Шапка
        
        for (int i = 0; i < appCount; i++) {
            int y = 65 + (i * 35);
            if (i == selected) drawRect(15, y - 5, 450, 30, 0xff285096); // Синяя плашка
            else drawRect(15, y - 5, 450, 30, 0xff141e32); // Темная плашка
        }

        sceGuFinish();
        sceGuSync(0, 0);
        
        pspDebugScreenSetXY(0, 2);
        pspDebugScreenPrintf("    === NEVS Store ===\n\n");
        for (int i = 0; i < appCount; i++) {
            if (i == selected) pspDebugScreenPrintf("  > %s (%s)\n", apps[i].name, apps[i].type);
            else pspDebugScreenPrintf("    %s (%s)\n", apps[i].name, apps[i].type);
        }
        
        pspDebugScreenSetXY(0, 30);
        pspDebugScreenPrintf("UP/DOWN: Vybor | HOME: Vyhod");

        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();
    }

    sceGuTerm();
    sceKernelExitGame();
    return 0;
}
