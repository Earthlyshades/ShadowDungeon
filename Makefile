GCC := gcc
FLAGS := -Wall -Wextra -g
FILES := src/engine.c src/entity.c src/history.c src/item.c src/map.c src/main.c
OUTFILE := ShadowDungeon.exe

.PHONY : ${OUTFILE}

${OUTFILE} : ${FILES}
	${GCC} ${FLAGS} ${FILES} -o ${OUTFILE}