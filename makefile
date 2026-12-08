TARGET = NEVS_Store
OBJS = main.o

# Подключаем oslib_mod (для графики), libpng и стандартные библиотеки PSP
LIBS = -losl -lpng -lz -lm -lpspdebug -lpspdisplay -lpspge -lpspctrl -lpspnet -lpspnet_inet -lpspnet_apctl -lpspnet_resolver -lpsputility -lpspkernel

# Флаги компиляции: оптимизация, отключение отладочной информации, поддержка VFPU
CFLAGS = -O2 -G0 -Wall
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)

# Компиляторы из PSPDEV
CC = psp-gcc
CXX = psp-g++
LD = psp-gcc
AR = psp-ar

# Автоматический поиск путей PSPDEV
PSPDEV = $(shell psp-config --pspdev-path)
PSPSDK = $(shell psp-config --pspsdk-path)

# Подключаем стандартный сборочный скрипт PSP
include $(PSPSDK)/lib/build.mak
