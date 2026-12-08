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

int showSaveMenu = 0; 
int saveOption = 0; 
int inSettings = 0;     
int settingsSelect = 0; 

// Глобальные настройки
int theme = 0; 
int useEnglish = 0; // 0 = Транслит, 1 = Английский (по умолчанию 0)

// Функция для перевода (Транслит / Английский)
const char* T(const char* translit, const char* english) {
    return (useEnglish == 0) ? translit : english;
}

void saveSettings() {
    FILE* fp = fopen("ms0:/PSP/GAME/NEVS_Store/config.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "%d %d", theme, useEnglish);
        fclose(fp);
    }
}

void loadSettings() {
    FILE* fp = fopen("ms0:/PSP/GAME/NEVS_Store/config.txt", "r");
    if (fp != NULL) {
        fscanf(fp, "%d %d", &theme, &useEnglish);
        fclose(fp);
    } else {
        // Если файла нет, ставим по умолчанию: Черная тема + Транслит
        theme = 0;
        useEnglish = 0;
    }
}

void loadApps() {
    FILE* fp = fopen("ms0:/PSP/GAME/NEVS_Store/apps.txt", "r");
    if (fp == NULL) {
        strcpy(apps[0].name, "GTA San Andreas"); strcpy(apps[0].type, "ISO");
        strcpy(apps[1].name, "Happy Wheels");    strcpy(apps[1].type, "HOMEBREW");
        appCount = 2;
    } else {
        appCount = 0;
        while (fscanf(fp, "%63s %15s", apps[appCount].name, apps[appCount].type) == 2 && appCount < 49) {
            appCount++;
        }
        fclose(fp);
    }
    // Добавляем пункт Настройки в конец
    strcpy(apps[appCount].name, "SETTINGS"); // Имя не важно, мы его заменим при отрисовке
    strcpy(apps[appCount].type, "SYS");
    appCount++;
}

// Цвета в зависимости от темы
u32 getBgColor() { return (theme == 0) ? RGBA(10, 20, 40, 255) : RGBA(240, 240, 240, 255); }
u32 getTextColor() { return (theme == 0) ? RGBA(255, 255, 255, 255) : RGBA(0, 0, 0, 255); }
u32 getHeaderColor() { return (theme == 0) ? RGBA(25, 40, 70, 255) : RGBA(200, 200, 200, 255); }
u32 getLineColor() { return (theme == 0) ? RGBA(80, 150, 255, 255) : RGBA(100, 100, 100, 255); }
u32 getSelectColor() { return (theme == 0) ? RGBA(40, 80, 150, 255) : RGBA(150, 180, 220, 255); }

int main() {
    pspDebugScreenInit();
    oslInit(0);
    oslInitGfx(OSL_PF_8888, 1);
    oslInitConsole();
    
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    loadSettings(); // Загружаем тему и язык
    loadApps();

    int selected = 0;
    SceCtrlData pad;
    int running = 1;

    while (running) {
        sceCtrlReadBufferPositive(&pad, 1);
        
        if (!showSaveMenu && !inSettings) {
            // Основное меню
            if (pad.Buttons & PSP_CTRL_UP) {
                selected--;
                if (selected < 0) {
                    selected = appCount - 1;
                    scrollOffset = (appCount > 5) ? appCount - 5 : 0;
                } else if (selected < scrollOffset) scrollOffset--;
                sceKernelDelayThread(150000); 
            }
            if (pad.Buttons & PSP_CTRL_DOWN) {
                selected++;
                if (selected >= appCount) {
                    selected = 0;
                    scrollOffset = 0;
                } else if (selected >= scrollOffset + 5) scrollOffset++;
                sceKernelDelayThread(150000);
            }
            if (pad.Buttons & PSP_CTRL_CROSS) {
                if (strcmp(apps[selected].type, "SYS") == 0) {
                    inSettings = 1; 
                    settingsSelect = 0;
                } else {
                    showSaveMenu = 1; 
                    saveOption = 0;   
                }
                sceKernelDelayThread(200000);
            }
            if (pad.Buttons & PSP_CTRL_HOME) running = 0; 

        } else if (inSettings) {
            // Меню настроек
            if (pad.Buttons & PSP_CTRL_UP) {
                settingsSelect--;
                if (settingsSelect < 0) settingsSelect = 2; 
                sceKernelDelayThread(150000);
            }
            if (pad.Buttons & PSP_CTRL_DOWN) {
                settingsSelect++;
                if (settingsSelect > 2) settingsSelect = 0;
                sceKernelDelayThread(150000);
            }
            if (pad.Buttons & PSP_CTRL_LEFT || pad.Buttons & PSP_CTRL_RIGHT) {
                if (settingsSelect == 0) {
                    theme = (theme == 0) ? 1 : 0; 
                    saveSettings();
                } else if (settingsSelect == 1) {
                    useEnglish = (useEnglish == 0) ? 1 : 0; 
                    saveSettings();
                }
                sceKernelDelayThread(200000);
            }
            if (pad.Buttons & PSP_CTRL_CROSS) {
                if (settingsSelect == 2) inSettings = 0; 
                sceKernelDelayThread(200000);
            }
            if (pad.Buttons & PSP_CTRL_CIRCLE) {
                inSettings = 0; 
                sceKernelDelayThread(200000);
            }

        } else if (showSaveMenu) {
            // Меню выбора папки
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

        // --- ОТРИСОВКА ---
        oslStartDrawing();
        
        oslDrawFillRect(0, 0, 480, 272, getBgColor());
        oslDrawFillRect(0, 0, 480, 50, getHeaderColor());
        oslDrawLine(0, 50, 480, 50, getLineColor()); 
        
        // Шапка
        oslDrawString(180, 15, "NEVS Store"); 
        
        // Список
        int visibleItems = 5; 
        for (int i = 0; i < visibleItems; i++) {
            int index = i + scrollOffset; 
            if (index >= appCount) break; 
            int y = 65 + (i * 35); 
            
            if (index == selected && !inSettings && !showSaveMenu) {
                oslDrawFillRect(15, y - 5, 450, 30, getSelectColor()); 
                oslDrawRect(15, y - 5, 450, 30, getLineColor()); 
            } else {
                oslDrawFillRect(15, y - 5, 450, 30, getHeaderColor()); 
            }
            
            char numStr[8];
            sprintf(numStr, "%d.", index + 1);
            oslDrawString(20, y, numStr); 
            
            // Если это пункт настроек, выводим переведенное название
            if (strcmp(apps[index].type, "SYS") == 0) {
                oslDrawString(40, y, T("Nastroiki", "Settings"));
                oslDrawString(400, y, "(SYS)");
            } else {
                oslDrawString(40, y, apps[index].name);
                if (strcmp(apps[index].type, "ISO") == 0) oslDrawString(420, y, "(ISO)");
                else if (strcmp(apps[index].type, "CSO") == 0) oslDrawString(420, y, "(CSO)");
                else oslDrawString(380, y, "(HOMEBREW)");
            }
            
            oslDrawLine(15, y + 30, 465, y + 30, getLineColor()); 
        }
        
        // Скроллбар
        if (appCount > visibleItems && !inSettings) {
            int barHeight = 200, barY = 65;
            int thumbHeight = barHeight / appCount;
            int thumbY = barY + (barHeight * scrollOffset) / appCount;
            oslDrawFillRect(465, barY, 5, barHeight, getHeaderColor());
            oslDrawFillRect(465, thumbY, 5, thumbHeight, getLineColor());
        }
        
        // Футер
        oslDrawFillRect(0, 250, 480, 22, getHeaderColor());
        oslDrawString(30, 253, T("UP/DOWN: Vybor | X: OK | HOME: Vyhod", "UP/DOWN: Select | X: OK | HOME: Exit"));

        // --- МЕНЮ НАСТРОЕК ---
        if (inSettings) {
            oslDrawFillRect(0, 0, 480, 272, RGBA(0, 0, 0, 200)); 
            oslDrawFillRect(60, 40, 360, 180, RGBA(30, 40, 60, 255));
            oslDrawRect(60, 40, 360, 180, RGBA(100, 150, 255, 255));
            
            oslDrawString(170, 55, T("NASTROIKI", "SETTINGS"));
            
            // Пункт 1: Тема
            if (settingsSelect == 0) oslDrawFillRect(80, 90, 320, 25, RGBA(50, 100, 200, 255));
            oslDrawString(90, 95, T("Tema:", "Theme:"));
            oslDrawString(200, 95, (theme == 0) ? T("< Chernaya >", "< Black >") : T("< Belaya >", "< White >"));
            
            // Пункт 2: Язык
            if (settingsSelect == 1) oslDrawFillRect(80, 125, 320, 25, RGBA(50, 100, 200, 255));
            oslDrawString(90, 130, T("Yazyk:", "Language:"));
            oslDrawString(200, 130, (useEnglish == 0) ? "< TransliT >" : "< English >");
            
            // Пункт 3: Назад
            if (settingsSelect == 2) oslDrawFillRect(80, 160, 320, 25, RGBA(50, 100, 200, 255));
            oslDrawString(90, 165, T("Nazad", "Back"));
            
            oslDrawString(90, 195, T("LEFT/RIGHT: Izmenit' | X: OK", "LEFT/RIGHT: Change | X: OK"));
        }

        // --- МЕНЮ СОХРАНЕНИЯ ---
        if (showSaveMenu) {
            oslDrawFillRect(0, 0, 480, 272, RGBA(0, 0, 0, 180)); 
            oslDrawFillRect(100, 80, 280, 100, RGBA(30, 40, 60, 255));
            oslDrawRect(100, 80, 280, 100, RGBA(100, 150, 255, 255));
            oslDrawString(140, 90, T("Kuda sohranit'?", "Where to save?")); 
            
            if (saveOption == 0) oslDrawFillRect(120, 115, 240, 25, RGBA(50, 100, 200, 255));
            else oslDrawFillRect(120, 115, 240, 25, RGBA(20, 30, 50, 255));
            oslDrawString(130, 120, T("Papka ISO", "ISO Folder"));
            
            if (saveOption == 1) oslDrawFillRect(120, 145, 240, 25, RGBA(50, 100, 200, 255));
            else oslDrawFillRect(120, 145, 240, 25, RGBA(20, 30, 50, 255));
            oslDrawString(130, 150, T("Papka PSP/GAME", "PSP/GAME Folder"));
            
            oslDrawString(120, 175, T("X: OK  O: Otmena", "X: OK  O: Cancel"));
        }
        
        oslEndDrawing();
        oslSyncFrame(); 
    }

    oslEndGfx();
    oslQuit();
    sceKernelExitGame();
    return 0;
}
