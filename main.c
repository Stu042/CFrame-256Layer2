//
//      ZX Spectrum Next z88dk simple example
//

// Nightly Builds
// http://nightly.z88dk.org/

#pragma output REGISTER_SP = 0xbfff

#include <arch/zxn.h> // ZX Spectrum Next architecture specfic functions
#include <im2.h>
#include <input.h>
#include <intrinsic.h>
#include <stdbool.h>
#include <stdint.h> // standard names for ints with no ambiguity
#include <z80.h>
#include <stdlib.h>

#include "FrameWork.h"
#include "FrontEnd.h"
#include "GamePlay.h"
#include "Kernel.h"
#include "data.h"

extern eGameState GameState;


// ****************************************************************************************
//  Handle the main loop and state changes
// ****************************************************************************************
void MainLoop(void) {
	while (1) {
		switch (GameState) {		// Do game states
			case State_InitFrontEnd:
				BankFrontEnd();
				FE_Init();
				SetState(State_FrontEnd);
				break;


			case State_InitGame:
				BankGamePlay();
				GP_Init();
				SetState(State_PopInit);
				break;

			// Game play goers here

			case State_SaveGame:
				GP_SaveGame();
				SetState(State_IsEndGame);
				break;
			
			case State_IsEndGame:
				if (GP_IsEndGame()) {
					SetState(State_QuitGame);
				} else {
					SetState(State_PopInit);
				}
				break;

			case State_QuitGame:
				GP_Quit();
				SetState(State_InitFrontEnd);
				break;

			default:
				SetState(State_InitFrontEnd);
				break;
		}
	}
}



// ************************************************************************************************************************
//  Main program start
// ************************************************************************************************************************
int main(void) {
	intrinsic_label(Main_Label);
	SetCpu14Mhz();
	NextReg(0x08, 10);	// 8=Enable 8-bit DACs (A,B,C,D), 2=Enable Turbosound	memory contention?
	//NextReg(0x5, 0x04);	// 60Hz mode
	NextReg(0x15, 33);	// 32=clipping works even in "over border" mode, 1 = Enable sprite visibility, SLU (Sprites are at top, Layer 2 under, Enhanced_ULA at bottom)
	NextReg(0x4b, 0xe3);	// sprite transparency
	SetTransparencyColourFallback(0xe3);
	BankKernel();		// page in kernel
	InitKernel();
	SetUpIRQs();
	XorShiftRndSeed();
	XorShiftRndSeed32();
	InitL2();
	Border(INK_BLACK);
	ClsL2(0);
	SwapL2();
	ClsL2(0);
	SwapL2();
	SetState(State_InitFrontEnd);
	MainLoop();

	return 0;
}
