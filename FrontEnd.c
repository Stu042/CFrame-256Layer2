//  ***************************************************************************************
//
//                              Simple Front End framework
//
//  ***************************************************************************************
#include <arch/zxn.h>           // ZX Spectrum Next architecture specfic functions
#include <stdint.h>             // standard names for ints with no ambiguity 
#include <z80.h>
#include <im2.h>
#include <intrinsic.h>
#include <stdbool.h>
#include <string.h>
#include <input.h>

#include "Kernel.h"
#include "FrontEnd.h"
#include "data.h"


#pragma output CRT_ORG_CODE = 0x4000


// internal protos


// internal data

//  ***************************************************************************************
//  Init the Front End system
//  State_InitFrontEnd
//  ***************************************************************************************
void FE_Init(void) {
	Border(INK_BLACK);
	ClsL2(0);
	PrintPropCentre(96, 240, "Any key to start game");
	strcpy(Buffer, MadeBy);
	strcpy(&Buffer[strlen(MadeBy)], Version);
	PrintPropCentre(184, 4, Buffer);
	VBlankSwap();
} 


//  ***************************************************************************************
//  Process the front end
//  State_FrontEnd
//  ***************************************************************************************
eGameState FE_Run(void) {
	HangForKey();
	return State_NewGame;
}

