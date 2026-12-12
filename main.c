name: Build PSP Homebrew

on: [push, workflow_dispatch]

jobs:
  build:
    runs-on: ubuntu-latest
    steps:
    - name: Checkout code
      uses: actions/checkout@v4

    - name: Download PSPDEV
      run: |
        wget -q https://github.com/pspdev/pspdev/releases/latest/download/pspdev-ubuntu-latest-x86_64.tar.gz -O pspdev.tar.gz
        mkdir -p pspdev
        tar -xzf pspdev.tar.gz -C pspdev --strip-components=1
        
    - name: Compile and Pack EBOOT
      run: |
        export PSPDEV=$PWD/pspdev
        export PATH=$PATH:$PSPDEV/bin
        
        # Компиляция
        psp-gcc -I. -I$PSPDEV/psp/sdk/include -O2 -G0 -Wall -D_PSP_FW_VERSION=600 -c -o main.o main.c
        
        # Линковка
        psp-gcc -L. -L$PSPDEV/psp/sdk/lib main.o -lpspgu -lpspgum -lpspvram -lpspctrl -lpspdebug -lpspdisplay -lpspge -lpspkernel -lm -o NEVS_Store.elf
        
        # Создание PARAM.SFO на лету (без всяких нулей)
        mksfo -d MEMSIZE=1 "NEVS Store" PARAM.SFO
        
        # Упаковка
        pack-pbp EBOOT.PBP PARAM.SFO NULL NULL NULL NULL NULL NEVS_Store.elf NULL

    - name: Upload EBOOT
      uses: actions/upload-artifact@v4
      with:
        name: NEVS_Store_EBOOT
            d_folder = 1; sceKernelDelayThread(150000); }

            if (selected_folder == 0) pspDebugScreenPrintf(" > [ PSP/GAME ] <\n");
            else pspDebugScreenPrintf("   [ PSP/GAME ]\n");

            if (selected_folder == 1) pspDebugScreenPrintf(" > [ PSP/ISO  ] <\n");
            else pspDebugScreenPrintf("   [ PSP/ISO  ]\n");

            printText(0, 7, "\n================================");
            if (is_translit) printText(0, 8, " X: Skachat | O: Nazad");
            else printText(0, 8, " X: Download | O: Back");

            if (pad.Buttons & PSP_CTRL_CROSS) {
                pspDebugScreenClear();
                printText(5, 10, "Downloading..."); // Тут будет реальное скачивание
                sceKernelDelayThread(2000000);
                app_state = 0;
            }
            if (pad.Buttons & PSP_CTRL_CIRCLE) {
                app_state = 0;
                sceKernelDelayThread(300000);
            }
        }

        // --- НАСТРОЙКИ ---
        else if (app_state == 2) {
            printText(0, 0, "================================");
            if (is_translit) printText(0, 1, "         NASTROYKI");
            else printText(0, 1, "          SETTINGS");
            printText(0, 2, "================================\n\n");

            // Выбор пункта настроек
            if (pad.Buttons & PSP_CTRL_UP) { selected_setting = 0; sceKernelDelayThread(150000); }
            if (pad.Buttons & PSP_CTRL_DOWN) { selected_setting = 1; sceKernelDelayThread(150000); }

            // Язык
            if (selected_setting == 0) {
                if (is_translit) printText(0, 4, " > Yazyk: TRANSLIT <");
                else printText(0, 4, " > Language: ENGLISH <");
            } else {
                if (is_translit) printText(0, 4, "   Yazyk: TRANSLIT");
                else printText(0, 4, "   Language: ENGLISH");
            }

            // Тема
            if (selected_setting == 1) {
                if (is_dark_theme) printText(0, 5, " > Tema: DARK <");
                else printText(0, 5, " > Tema: LIGHT <");
            } else {
                if (is_dark_theme) printText(0, 5, "   Tema: DARK");
                else printText(0, 5, "   Tema: LIGHT");
            }

            printText(0, 8, "\n================================");
            if (is_translit) printText(0, 9, " X: Izmenit | O: Nazad");
            else printText(0, 9, " X: Change | O: Back");

            // Изменение настроек
            if (pad.Buttons & PSP_CTRL_CROSS) {
                if (selected_setting == 0) is_translit = !is_translit; // Переключить язык
                if (selected_setting == 1) is_dark_theme = !is_dark_theme; // Переключить тему
                sceKernelDelayThread(300000);
            }

            // Выход
            if (pad.Buttons & PSP_CTRL_CIRCLE) {
                app_state = 0;
                sceKernelDelayThread(300000);
            }
        }
        
        sceDisplayWaitVblankStart();
    }
    return 0;
}
        path: EBOOT.PBP
