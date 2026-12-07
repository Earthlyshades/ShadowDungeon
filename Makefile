GCC = gcc
FLAGS = -Wall -Wextra -g
FILES = engine.c entity.c history.c item.c main.c
OUTFILE = ShadowDungeon.exe

.PHONY : ${OUTFILE}

${OUTFILE} : ${FILES}
	GCC ${FLAGS} ${FILES} -o ${OUTFILE}