
CC=zcc -v
CFLAGS= +zxn -mz80n -vn -c -SO3 --list --lstcwd --c-code-in-asm --opt-code-size -clib=sdcc_iy -pragma-include:zpragma.inc --max-allocs-per-node300000

ODIR=obj
LDIR=lib
LIBS=-lm



OBJS =	obj/main.o obj/data.o obj/Kernel.o obj/KernelAsm.o obj/IRQsAsm.o \
	obj/FrontEnd.o obj/FrontEndAsm.o \
	obj/GamePlay.o obj/GamePlayAsm.o obj/GameStd.o 
	


kingdom.nex: $(OBJS) 
	$(CC) +zxn -vn -m --list --lstcwd --c-code-in-asm -clib=sdcc_iy -Cz"--clean" -pragma-include:zpragma.inc -startup=1 $(OBJS) -o prog.nex -create-app -subtype=nex


# Main program at $8000
obj/main.o: 	main.c FrameWork.h Kernel.h FrontEnd.h GamePlay.h
		$(CC) $(CFLAGS) -o obj/main.o main.c

obj/data.o: 	data.c FrameWork.h Kernel.h
		$(CC) $(CFLAGS) -o obj/data.o data.c


# Kernel section
obj/Kernel.o: Kernel.c Kernel.h includes.inc
	$(CC) $(CFLAGS) --codesegPAGE_02_KERNEL_CODE --constsegPAGE_02_KERNEL_CODE -o obj/Kernel.o Kernel.c
obj/KernelAsm.o: KernelAsm.asm includes.inc
	$(CC) $(CFLAGS) --codesegPAGE_02_KERNEL_CODE --constsegPAGE_02_KERNEL_CODE -o obj/KernelAsm.o KernelAsm.asm

obj/IRQsAsm.o: IRQsAsm.asm includes.inc
	$(CC) $(CFLAGS) --codesegPAGE_02_KERNEL_IRQ --constsegPAGE_02_KERNEL_IRQ -o obj/IRQsAsm.o IRQsAsm.asm


# Front End overlay
obj/FrontEnd.o: FrontEnd.c FrontEnd.h FrameWork.h Kernel.h
	$(CC) $(CFLAGS) --codesegPAGE_08_FRONTEND_SEG --constsegPAGE_08_FRONTEND_SEG -o obj/FrontEnd.o FrontEnd.c 
obj/FrontEndAsm.o: FrontEndAsm.asm
	$(CC) $(CFLAGS) --codesegPAGE_08_FRONTEND_SEG --constsegPAGE_08_FRONTEND_SEG -o obj/FrontEndAsm.o FrontEndAsm.asm

# Game Play overlay
obj/GamePlay.o: GamePlay.c FrameWork.h Kernel.h
	$(CC) $(CFLAGS) --codesegPAGE_06_GAMEPLAY_SEG --constsegPAGE_06_GAMEPLAY_SEG -o obj/GamePlay.o GamePlay.c
obj/GamePlayAsm.o: GamePlayAsm.asm
	$(CC) $(CFLAGS) --codesegPAGE_08_FRONTEND_SEG --constsegPAGE_08_FRONTEND_SEG -o obj/GamePlayAsm.o GamePlayAsm.asm	



# Game Play, standard functions
obj/GameStd.o: GameStd.c FrameWork.h Kernel.h
	$(CC) $(CFLAGS) --codesegPAGE_06_GAMEPLAY_SEG --constsegPAGE_06_GAMEPLAY_SEG -o obj/GameStd.o GameStd.c



clean:
	rm -f obj/*.o 
	rm -f *.o 
	rm -f *.lis
	rm -f *.bin
	rm -f *.nex
	rm -f *.map


