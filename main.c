#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>
#include <string.h>
#include <stdio.h>

PSP_MODULE_INFO("NEVS_Store", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

const char* games[] = {
    "Grand Theft Auto",
    "Cuphead",
    "Minecraft",
    "Five Nights at Freddy's",
    "God of War"
};
int total_games = 5;
int selected_game = 0;
int scroll_offset = 0;
int app_state = 0; 
int selected_folder = 0; 

int is_dark_theme = 1; 
int is_translit = 0;   
int selected_setting = 0; 

int main() {
    pspDebugScreenInit();
    
    SceCtrlData pad;
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    while (1) {
        sceCtrlReadBufferPositive(&pad, 1);

        if (is_dark_theme) {
            pspDebugScreenSetBackColor(0x00000000);
            pspDebugScreenSetTextColor(0xFFFFFFFF);
        } else {
            pspDebugScreenSetBackColor(0xFFFFFFFF);
            pspDebugScreenSetTextColor(0x00000000);
        }
        
        pspDebugScreenClear();

        if (pad.Buttons & PSP_CTRL_RTRIGGER) {
            app_state = 2;
            sceKernelDelayThread(300000);
        }

        if (app_state == 0) {
            pspDebugScreenSetXY(0, 0);
            pspDebugScreenPrintf("================================\n");
            pspDebugScreenPrintf("         NEVS STORE\n");
            pspDebugScreenPrintf("================================\n\n");

            if (pad.Buttons & PSP_CTRL_UP) {
                if (selected_game > 0) {
                    selected_game--;
                    if (selected_game < scroll_offset) scroll_offset--;
                }
                sceKernelDelayThread(150000);
            }
            if (pad.Buttons & PSP_CTRL_DOWN) {
                if (selected_game < total_games - 1) {
                    selected_game++;
                    if (selected_game >= scroll_offset + 5) scroll_offset++;
                }
                sceKernelDelayThread(150000);
            }

            for (int i = 0; i < 5; i++) {
                int game_index = scroll_offset + i;
                if (game_index >= total_games) break;
                if (game_index == selected_game) {
                    pspDebugScreenPrintf(" > %s <\n", games[game_index]);
                } else {
                    pspDebugScreenPrintf("   %s\n", games[game_index]);
                }
            }

            pspDebugScreenSetXY(0, 9);
            pspDebugScreenPrintf("================================\n");
            if (is_translit) {
                pspDebugScreenPrintf(" Vverh/Vniz: Spisok | X: Vybor\n");
                pspDebugScreenPrintf(" R: Nastroyki\n");
            } else {
                pspDebugScreenPrintf(" Up/Down: List | X: Select\n");
                pspDebugScreenPrintf(" R: Settings\n");
            }

            if (pad.Buttons & PSP_CTRL_CROSS) {
                app_state = 1;
                sceKernelDelayThread(300000);
            }
        }

        else if (app_state == 1) {
            pspDebugScreenSetXY(0, 0);
            pspDebugScreenPrintf("================================\n");
            if (is_translit) pspDebugScreenPrintf("  Kuda skachat: %s\n", games[selected_game]);
            else pspDebugScreenPrintf("  Download to: %s\n", games[selected_game]);
            pspDebugScreenPrintf("================================\n\n");

            if (pad.Buttons & PSP_CTRL_UP) { selected_folder = 0; sceKernelDelayThread(150000); }
            if (pad.Buttons & PSP_CTRL_DOWN) { selected_folder = 1; sceKernelDelayThread(150000); }

            if (selected_folder == 0) pspDebugScreenPrintf(" > [ PSP/GAME ] <\n");
            else pspDebugScreenPrintf("   [ PSP/GAME ]\n");

            if (selected_folder == 1) pspDebugScreenPrintf(" > [ PSP/ISO  ] <\n");
            else pspDebugScreenPrintf("   [ PSP/ISO  ]\n");

            pspDebugScreenSetXY(0, 7);");
            if (is_translit) pspDebugScreenPrintf(" X: Skachat | O: Nazad\n");
            else pspDebugScreenPrintf(" X: Download | O: Back\n");

            if (pad.Buttons & PSP_CTRL_CROSS) {
                pspDebugScreenClear();
                pspDebugScreenSetXY(5, 10);
                pspDebugScreenPrintf("Downloading...");
                sceKernelDelayThread(2000000);
                app_state = 0;
            }
            if (pad.Buttons & PSP_CTRL_CIRCLE) {
                app_state = 0;
                sceKernelDelayThread(300000);
            }
        }

        else if (app_state == 2) {
            pspDebugScreenSetXY(0, 0);
            pspDebugScreenPrintf("================================\n");
            if (is_translit) pspDebugScreenPrintf("         NASTROYKI\n");
            else pspDebugScreenPrintf("          SETTINGS\n");
            pspDebugScreenPrintf("================================\n\n");

            if (pad.Buttons & PSP_CTRL_UP) { selected_setting = 0; sceKernelDelayThread(150000); }
            if (pad.Buttons & PSP_CTRL_DOWN) { selected_setting = 1; sceKernelDelayThread(150000); }

            if (selected_setting == 0) {
                if (is_translit) pspDebugScreenPrintf(" > Yazyk: TRANSLIT <\n");
                else pspDebugScreenPrintf(" > Language: ENGLISH <\n");
            } else {
                if (is_translit) pspDebugScreenPrintf("   Yazyk: TRANSLIT\n");
                else pspDebugScreenPrintf("   Language: ENGLISH\n");
            }

            if (selected_setting == 1) {
                if (is_dark_theme) pspDebugScreenPrintf(" > Tema: DARK <\n");
                else pspDebugScreenPrintf(" > Tema: LIGHT <\n");
            } else {
                if (is_dark_theme) pspDebugScreenPrintf("   Tema: DARK\n");
                else pspDebugScreenPrintf("   Tema: LIGHT\n");
            }

            pspDebugScreenSetXY(0, 8);
            pspDebugScreenPrintf("================================\n");
            if (is_translit) pspDebugScreenPrintf(" X: Izmenit | O: Nazad\n");
            else pspDebugScreenPrintf(" X: Change | O: Back\n");

            if (pad.Buttons & PSP_CTRL_CROSS) {
                if (selected_setting == 0) is_translit = !is_translit;
                if (selected_setting == 1) is_dark_theme = !is_dark_theme;
                sceKernelDelayThread(300000);
            }

            if (pad.Buttons & PSP_CTRL_CIRCLE) {
                app_state = 0;
                sceKernelDelayThread(300000);
            }
        }
        
        sceDisplayWaitVblankStart();
    }
    return 0;
}
            pspDebugScreenPrintf("================================\n
