#include <assert.h>
#include <stdio.h>

#define attr_public
#include "../src/main.c"

static struct proc_info s_info;
static int s_hooks, s_roots, s_loads, s_constructs;

int sys_sdk_proc_info(struct proc_info *info) {
    *info = s_info;
    return 0;
}

void Detour_Construct(Detour *detour, DetourMode mode) {
    assert(mode == DetourMode_x64);
    detour->Mode = mode;
    s_constructs++;
}

void *Detour_DetourFunction(Detour *detour, uint64_t target, void *hook) {
    assert(detour == &g_detour);
    assert(target == s_info.base_address + OFF_GET_PLAYER_PED);
    assert(hook == (void *)hk_tick);
    s_hooks++;
    return hook;
}

void Detour_RestoreFunction(Detour *detour) { (void)detour; }
void Detour_Destroy(Detour *detour) { (void)detour; }
void config_load(void) { s_loads++; }
void features_build_root(void) {}
void features_apply_all(uint64_t base) { (void)base; }
void ui_toggle_open_with_r1_o(void) {}
int ui_is_open(void) { return 0; }
void ui_tick(void) {}

void ui_set_root(void (*page)(void)) {
    assert(page == features_build_root);
    s_roots++;
}

static void check_start(const char *titleid, const char *version, int accepted) {
    assert(strlen(titleid) < sizeof s_info.titleid);
    assert(strlen(version) < sizeof s_info.version);
    s_info = (struct proc_info){0};
    strcpy(s_info.titleid, titleid);
    strcpy(s_info.version, version);
    s_info.base_address = 0x400000;
    s_hooks = s_roots = s_loads = s_constructs = 0;
    g_base = 0;

    assert(module_start(0, NULL) == 0);
    if (s_hooks != accepted)
        fprintf(stderr, "startup gate: %s %s expected %d hook, got %d\n",
                titleid, version, accepted, s_hooks);
    assert(s_hooks == accepted);
    assert(s_roots == accepted && s_loads == accepted && s_constructs == accepted);
    assert(g_base == (accepted ? s_info.base_address : 0));
    assert(module_stop(0, NULL) == 0);
}

int main(void) {
    check_start("CUSA08519", "01.32", 1);
    check_start("CUSA08519", "1.32", 1);
    check_start("CUSA03041", "01.32", 1);
    check_start("CUSA03041", "1.32", 1);

    const char *titles[] = {"CUSA08519", "CUSA03041"};
    const char *versions[] = {"", "1.3", "1.31", "01.31", "1.33", "01.33",
                              "11.32", "1.320", "1.32x", "x1.32"};
    for (size_t i = 0; i < sizeof titles / sizeof titles[0]; i++)
        for (size_t j = 0; j < sizeof versions / sizeof versions[0]; j++)
            check_start(titles[i], versions[j], 0);

    check_start("CUSA00000", "01.32", 0);
    check_start("CUSA08568", "01.32", 0);
    check_start("", "01.32", 0);
    check_start("CUSA030410", "01.32", 0);
    puts("startup region and version tests passed");
    return 0;
}
