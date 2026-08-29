BIN_BD=build/bin
BD:=$(BIN_BD)
LIB_BD=build/lib
BD:=$(BD) $(LIB_BD)
OBJ_BD=build/obj
BD:=$(BD) $(OBJ_BD)

CMD_C=./compile_commands.json
BEAR_C=bear --append --output $(CMD_C) --

STD:=gnu23
CC:=gcc
AR=ar
RA=ranlib

all: release

LIBS+=-lssl -lcrypto
SYSTEM:=lin
FLAGS:=-std=$(STD) -DMG_TLS=MG_TLS_OPENSSL

ifeq ($(SYSTEM), win)
CC=x86_64-w64-mingw32-gcc
AR=x86_64-w64-mingw32-ar
RA=x86_64-w64-mingw32-ranlib
endif

ifeq ($(OS), Windows_NT)
SYSTEM:=win
endif

ifeq ($(SYSTEM), win)
LIBS:=-lws2_32
FLAGS:=-DMG_ENABLE_WINSOCK
endif

FLAGS:=$(CFLAGS) $(FLAGS) -Iinc -Isrc -Wall

.PHONY: dev
dev: FLAGS:=$(FLAGS) -Wall -Wextra -g -O0 -DDEBUG
dev: CC:= $(BEAR_C) $(CC)
dev: dirs proxy

.PHONY: release
release: FLAGS:=$(FLAGS) -O3
release: dirs proxy

dirs:
	mkdir -p $(BD)

install: release
	cp -t /usr/local/bin $(BIN_L)

clean:
	rm -rf build

mg_src=$(wildcard inc/mongoose/*.c)
so5_src=$(wildcard ./src/*.c)

$(info SYSTEM)

ifeq ($(SYSTEM), win)
build/bin/proxy.exe: src/main.c $(so5_src) $(mg_src)
	$(CC) $(FLAGS) -o $@.exe $^ $(LIBS)
endif
ifeq ($(SYSTEM), lin)
build/bin/proxy: src/main.c $(so5_src) $(mg_src)
	$(CC) $(FLAGS) -o $@ $^ $(LIBS)
endif

.PHONY: proxy
ifeq ($(SYSTEM), win)
proxy: build/bin/proxy.exe
endif
ifeq ($(SYSTEM), lin)
proxy: build/bin/proxy
endif
