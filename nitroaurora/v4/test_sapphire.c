/* Host tests of exact v4 helper headers, no simulated firmware claim. */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>
#define STATIC static
#define IN
#define OUT
#define CONST const
#define VOID void
#define BOOLEAN bool
#define TRUE true
#define FALSE false
typedef uint64_t UINT64;
typedef uint32_t UINT32;
typedef int32_t INT32;
typedef uint8_t UINT8;
typedef size_t UINTN;
typedef uint16_t CHAR16;
static UINT64 DivU64x32(UINT64 a,UINT32 b){return a/b;}
static UINT64 DivU64x64Remainder(UINT64 a,UINT64 b,UINT64 *r){if(r)*r=a%b;return a/b;}
static UINT64 MultU64x32(UINT64 a,UINT32 b){return a*b;}
#define AsciiStrCmp strcmp
enum {GuiPointerPrimaryDown,GuiPointerPrimaryUp,GuiPointerPrimaryDoubleClick};
enum {OC_BOOT_WINDOWS=1,OC_BOOT_APPLE_OS=2,OC_BOOT_APPLE_RECOVERY=3,OC_BOOT_EXTERNAL_TOOL=4};
typedef struct {const char *PickerVariant; bool PickerAudioAssist;} OC_PICKER_CONTEXT;
typedef struct {
 const void *DevicePath; bool IsExternal,IsGeneric,IsFolder,IsAppleInstaller,IsCdrom,IsCustom,IsBootEntryProtocol;
 unsigned Type;
} OC_BOOT_ENTRY;
#include "NitroAuroraTimer.h"
#include "NitroAuroraClick.h"
static void checklabel(UINT32 t,const char *expected){
 CHAR16 label[13];
 UINTN n=NitroTimerFormat(t,label);
 assert(n==strlen(expected));
 for(size_t j=0;j<n;j++)assert(label[j]==(unsigned char)expected[j]);
 assert(label[n]==0);
}
int main(void) {
 assert(NitroTimerSeconds(10,0)==10);
 assert(NitroTimerSeconds(10,1999999999)==9);
 assert(NitroTimerSeconds(10,2000000000)==8);
 assert(NitroTimerSeconds(10,9999999999ULL)==1);
 assert(NitroTimerSeconds(10,10000000000ULL)==0);
 assert(NitroTimerSeconds(0,0)==0);
 assert(NitroTimerSeconds(UINT32_MAX,0)==UINT32_MAX);
 assert(NitroTimerRingSteps(8,0)==128);
 assert(NitroTimerRingSteps(8,2ULL*1000000000)==96);
 assert(NitroTimerRingSteps(8,4ULL*1000000000)==64);
 assert(NitroTimerRingSteps(8,6ULL*1000000000)==32);
 assert(NitroTimerRingSteps(8,7999999999ULL)==1);
 assert(NitroTimerRingSteps(8,8000000000ULL)==0);
 assert(NitroTimerRingSteps(0,0)==0);
 assert(NitroTimerRingSteps(UINT32_MAX,0)==128);
 assert(NitroTimerRingSteps(UINT32_MAX,(UINT64)UINT32_MAX*1000000000ULL-1)==1);
 checklabel(0,"0 s"); checklabel(8,"8 s"); checklabel(59,"59 s");
 checklabel(600,"600 s"); checklabel(UINT32_MAX,"4294967295 s");
 // An arc must only grow as its step count grows, for any sampled direction.
 unsigned n=0;
 for(int u=-128;u<=128;u++)for(int v=-128;v<=128;v++){
  if(!u&&!v)continue;
  bool previously=false;
  for(unsigned steps=0;steps<=128;steps++){
   int32_t x,y;NitroRingEnd(steps,&x,&y);
   bool active=NitroRingPixelActive(steps,u,v,x,y);
   assert(!previously||active);previously=active;
   n++;
  }
 }
 int32_t x,y;NitroRingEnd(32,&x,&y);
 assert(NitroRingPixelActive(32,1,0,x,y));
 assert(NitroRingPixelActive(32,0,1,x,y));
 assert(!NitroRingPixelActive(32,-1,0,x,y));
 NitroRingEnd(64,&x,&y);assert(NitroRingPixelActive(64,-1,0,x,y));
 assert(!NitroRingPixelActive(64,0,-1,x,y));
 NitroRingEnd(96,&x,&y);assert(NitroRingPixelActive(96,0,-1,x,y));
 OC_PICKER_CONTEXT c={.PickerVariant="DeskCJ\\NitroAurora"};
 int aa=0,bb=0;
 OC_BOOT_ENTRY e={.DevicePath=&aa,.Type=OC_BOOT_WINDOWS};
 assert(NitroSingleClickEnabled(&c,&e));e.Type=OC_BOOT_APPLE_OS;
 assert(NitroSingleClickEnabled(&c,&e));
 e.Type=OC_BOOT_APPLE_RECOVERY;assert(!NitroSingleClickEnabled(&c,&e));
 e.Type=OC_BOOT_EXTERNAL_TOOL;assert(!NitroSingleClickEnabled(&c,&e));
 e.Type=OC_BOOT_WINDOWS;e.IsExternal=true;assert(!NitroSingleClickEnabled(&c,&e));e.IsExternal=false;
 e.IsAppleInstaller=true;assert(!NitroSingleClickEnabled(&c,&e));e.IsAppleInstaller=false;
 e.IsBootEntryProtocol=true;assert(!NitroSingleClickEnabled(&c,&e));e.IsBootEntryProtocol=false;
 c.PickerAudioAssist=true;assert(!NitroSingleClickEnabled(&c,&e));c.PickerAudioAssist=false;
 c.PickerVariant="Acidanthera\\GoldenGate";assert(!NitroSingleClickEnabled(&c,&e));
 const void *armed=NULL;
 // release without down is inert.
 assert(!NitroClickTransition(true,true,false,GuiPointerPrimaryUp,&aa,&armed));
 // True down arms, double-click event does not boot, up boots once.
 assert(!NitroClickTransition(true,true,false,GuiPointerPrimaryDown,&aa,&armed));assert(armed==&aa);
 assert(!NitroClickTransition(true,true,false,GuiPointerPrimaryDoubleClick,&aa,&armed));assert(armed==&aa);
 assert(NitroClickTransition(true,true,false,GuiPointerPrimaryUp,&aa,&armed));assert(!armed);
 assert(!NitroClickTransition(true,true,false,GuiPointerPrimaryUp,&aa,&armed));
 // Starting outside and then dragging in does not arm.
 assert(!NitroClickTransition(true,false,false,GuiPointerPrimaryDown,&aa,&armed));
 assert(!NitroClickTransition(true,true,true,GuiPointerPrimaryDown,&aa,&armed));
 assert(!NitroClickTransition(true,true,false,GuiPointerPrimaryUp,&aa,&armed));
 // Drag out and back cancels.
 assert(!NitroClickTransition(true,true,false,GuiPointerPrimaryDown,&aa,&armed));
 assert(!NitroClickTransition(true,false,true,GuiPointerPrimaryDown,&aa,&armed));assert(!armed);
 assert(!NitroClickTransition(true,true,true,GuiPointerPrimaryDown,&aa,&armed));
 assert(!NitroClickTransition(true,true,false,GuiPointerPrimaryUp,&aa,&armed));
 // Different target cannot boot.
 assert(!NitroClickTransition(true,true,false,GuiPointerPrimaryDown,&aa,&armed));
 assert(!NitroClickTransition(true,true,false,GuiPointerPrimaryUp,&bb,&armed));
 assert(!NitroClickTransition(false,true,false,GuiPointerPrimaryDown,&aa,&armed));
 assert(!NitroClickTransition(false,true,false,GuiPointerPrimaryUp,&aa,&armed));
 printf("PASS: exact v4 timer and click helpers; %u monotonic arc comparisons; boundary/click cases\n",n);
}
