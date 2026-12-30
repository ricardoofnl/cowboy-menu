#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>

struct proc_info {
    int pid;
    char name[40];
    char path[64];
    char titleid[16];
    char contentid[64];
    char version[6];
    uint64_t base_address;
} __attribute__((packed));

typedef enum {
    DetourMode_x64,
    DetourMode_x32
} DetourMode;

typedef struct {
    DetourMode Mode;
    void *StubPtr;
    size_t StubSize;
    void *FunctionPtr;
    void *TrampolinePtr;
    void *HookPtr;
    uint8_t JumpInstructions64[14];
    uint8_t JumpInstructions32[5];
} Detour;

#define Detour_Stub(This, Type, ...) (((Type)((This)->StubPtr))(__VA_ARGS__))

int sys_sdk_proc_info(struct proc_info *info);
void *Detour_DetourFunction(Detour *This, uint64_t FunctionPtr, void *HookPtr);
void Detour_Construct(Detour *This, DetourMode Mode);
void Detour_RestoreFunction(Detour *This);
void Detour_Destroy(Detour *This);
