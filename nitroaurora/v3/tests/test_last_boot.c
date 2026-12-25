#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <stddef.h>
#define STATIC static
#define CONST const
#define IN
#define OUT
#define VOID void
typedef unsigned char UINT8;
typedef uint32_t UINT32;
typedef size_t UINTN;
typedef unsigned char BOOLEAN;
typedef uint64_t EFI_STATUS;
typedef struct { uint32_t a; uint16_t b,c; uint8_t d[8]; } EFI_GUID;
#define EFI_SUCCESS 0
#define EFI_NOT_FOUND 14
#define EFI_COMPROMISED_DATA 33
#define EFI_BUFFER_TOO_SMALL 5
#define EFI_DEVICE_ERROR 7
#define EFI_ERROR(x) ((x)!=EFI_SUCCESS)
#define EFI_VARIABLE_NON_VOLATILE 1
#define EFI_VARIABLE_BOOTSERVICE_ACCESS 2
#define OC_BOOT_WINDOWS (1u<<5)
#define OC_BOOT_APPLE_OS (1u<<1)
#define OC_BOOT_APPLE_RECOVERY (1u<<2)
#define OC_BOOT_UNKNOWN 1u
#define AsciiStrCmp strcmp
typedef struct {const char *PickerVariant;} OC_PICKER_CONTEXT;
typedef struct { void *DevicePath; UINT32 Type, EntryIndex; BOOLEAN IsExternal, IsGeneric, IsFolder, IsAppleInstaller, IsCdrom, IsCustom, IsBootEntryProtocol; } OC_BOOT_ENTRY;
typedef struct { OC_PICKER_CONTEXT *PickerContext; UINTN BootEntryCount; OC_BOOT_ENTRY *DefaultEntry; } OC_BOOT_CONTEXT;
static int exists=0, writes=0, error=0, setError=0;
static UINT8 saved=0;
static UINT32 attrs=3;
static UINTN storedSize=1;
static EFI_STATUS Get(const wchar_t *name,EFI_GUID *guid,UINT32 *at,UINTN *n,void *buf) {
  assert(wcscmp(name,L"DeskCJLastBoot")==0 && guid->a==0x5b152431);
  if(error) return error;
  if(!exists) return EFI_NOT_FOUND;
  if(*n<storedSize){*n=storedSize;return EFI_BUFFER_TOO_SMALL;}
  *at=attrs;*n=storedSize;
  if(storedSize) *(UINT8*)buf=saved;
  return EFI_SUCCESS;
}
static EFI_STATUS Set(const wchar_t *name,EFI_GUID *guid,UINT32 at,UINTN n,void *buf) {
  assert(wcscmp(name,L"DeskCJLastBoot")==0 && guid->a==0x5b152431 && at==3 && n==1);
  ++writes;if(setError)return EFI_DEVICE_ERROR;
  saved=*(UINT8*)buf;exists=1;attrs=at;storedSize=n;return EFI_SUCCESS;
}
static struct { EFI_STATUS (*GetVariable)(const wchar_t*,EFI_GUID*,UINT32*,UINTN*,void*); EFI_STATUS (*SetVariable)(const wchar_t*,EFI_GUID*,UINT32,UINTN,void*); } runtime={Get,Set},*gRT=&runtime;
#include "NitroAuroraLastBoot.h"
int main(void) {
  OC_PICKER_CONTEXT picker={"DeskCJ\\NitroAurora"}, other={"Acidanthera\\GoldenGate"};
  OC_BOOT_ENTRY win={(void*)1,OC_BOOT_WINDOWS,1}, mac={(void*)1,OC_BOOT_APPLE_OS,2}, recovery={(void*)1,OC_BOOT_APPLE_RECOVERY,3}, generic={(void*)1,OC_BOOT_UNKNOWN,4}, secondmac={(void*)1,OC_BOOT_APPLE_OS,4};
  OC_BOOT_ENTRY *entries[]={&win,&mac,&recovery,&generic};
  OC_BOOT_CONTEXT ctx={&picker,4,&win};
  NitroLastBootRestore(&ctx,entries);assert(ctx.DefaultEntry==&win && writes==0);
  NitroLastBootRemember(&ctx,entries,&mac);assert(saved==2 && writes==1);
  NitroLastBootRestore(&ctx,entries);assert(ctx.DefaultEntry==&mac);
  NitroLastBootRemember(&ctx,entries,&mac);assert(writes==1);
  NitroLastBootRemember(&ctx,entries,&win);assert(saved==1 && writes==2);
  NitroLastBootRestore(&ctx,entries);assert(ctx.DefaultEntry==&win);
  NitroLastBootRemember(&ctx,entries,&recovery);NitroLastBootRemember(&ctx,entries,&generic);assert(writes==2);
  mac.IsExternal=1;NitroLastBootRemember(&ctx,entries,&mac);assert(writes==2);mac.IsExternal=0;
  ctx.PickerContext=&other;NitroLastBootRemember(&ctx,entries,&mac);assert(writes==2);ctx.PickerContext=&picker;
  saved=2;entries[3]=&secondmac;ctx.DefaultEntry=&win;NitroLastBootRestore(&ctx,entries);assert(ctx.DefaultEntry==&win);NitroLastBootRemember(&ctx,entries,&mac);assert(writes==2);entries[3]=&generic;
  saved=255;NitroLastBootRestore(&ctx,entries);assert(ctx.DefaultEntry==&win);NitroLastBootRemember(&ctx,entries,&mac);assert(writes==2);
  saved=2;attrs=7;NitroLastBootRestore(&ctx,entries);assert(ctx.DefaultEntry==&win);NitroLastBootRemember(&ctx,entries,&mac);assert(writes==2);
  attrs=3;storedSize=2;NitroLastBootRestore(&ctx,entries);assert(ctx.DefaultEntry==&win);NitroLastBootRemember(&ctx,entries,&mac);assert(writes==2);
  storedSize=1;error=EFI_DEVICE_ERROR;NitroLastBootRemember(&ctx,entries,&mac);assert(writes==2);
  error=0;exists=0;setError=1;NitroLastBootRemember(&ctx,entries,&mac);assert(!exists && writes==3);
  puts("PASS: remembered OS, fallback, excluded tools/USB/recovery, duplicate OS, invalid NVRAM, write failure and no duplicate writes.");
  return 0;
}
