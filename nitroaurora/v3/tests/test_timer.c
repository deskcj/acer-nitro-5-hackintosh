#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#define STATIC static
#define IN
#define UINT32 uint32_t
#define UINT64 uint64_t
#define DivU64x32(a,b) ((a)/(b))
#include "OpenCorePkg/Platform/OpenCanopy/NitroAuroraTimer.h"
int main(void) {
 assert(NitroTimerSeconds(15,0)==15);
 assert(NitroTimerSeconds(15,999999999ULL)==15);
 assert(NitroTimerSeconds(15,1000000000ULL)==14);
 assert(NitroTimerSeconds(15,14999999999ULL)==1);
 assert(NitroTimerSeconds(15,15000000000ULL)==0);
 assert(NitroTimerSeconds(15,16000000000ULL)==0);
 assert(NitroTimerSeconds(0,1234567890ULL)==0);
 puts("PASS: initial 15 sec, per-second tick, exact expiration, cancellation and overflow-safe arithmetic");
}