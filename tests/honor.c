#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "../src/natives.h"

static uint64_t fake_nat_call(uint64_t base, uint64_t off, const uint64_t *args, uint32_t count);

#define nat_call fake_nat_call
#include "../src/features.c"
#undef nat_call

uint64_t g_base;

static int stat_calls, stat_value;

static uint64_t fake_nat_call(uint64_t base, uint64_t off, const uint64_t *a, uint32_t n) {
  (void)base;
  assert(off == OFF_STAT_ID_SET_INT);
  assert(n == 3);
  const uint32_t *id = (const uint32_t *)(uintptr_t)a[0];
  assert(id[0] == STAT_HASH_HONOR_CURRENT);
  assert(id[1] == 0 && id[2] == 0 && id[3] == 0);
  assert(a[2] == 1);
  stat_value = (int32_t)a[1];
  stat_calls++;
  return 1;
}

int main(void) {
  // 0x18000 covers the block table, flags, one block and the honour/unlock slots.
  uint8_t *image = calloc(1, 0x18000);
  assert(image);
  g_base = (uint64_t)(uintptr_t)image - OFF_GLOBAL_BLOCK_TABLE;

  uint64_t *table = (uint64_t *)(image);
  uint8_t *loaded = image + (OFF_GLOBAL_BLOCK_LOADED - OFF_GLOBAL_BLOCK_TABLE);
  int *honor = (int *)(image + 0x1000 + (size_t)GLOBAL_HONOR_INDEX * 8);
  int *unlock = (int *)(image + 0x1000 + (size_t)GLOBAL_HONOR_UNLOCK_INDEX * 8);
  table[0] = (uint64_t)(uintptr_t)(image + 0x1000);

  // nothing is readable until the vm has marked block 0 loaded
  honor_write(80);
  assert(stat_calls == 0 && *honor == 0);
  assert(honor_get() == 0);
  assert(honor_limit() == HONOR_NARROW_LIMIT);

  loaded[0] = 1;
  *honor = 120;
  *unlock = 0;                                // story still on the narrow range
  assert(honor_get() == 120);
  assert(honor_limit() == HONOR_NARROW_LIMIT);

  honor_write(1000);
  assert(*honor == HONOR_NARROW_LIMIT && stat_value == HONOR_NARROW_LIMIT && stat_calls == 1);
  honor_write(-1000);
  assert(*honor == -HONOR_NARROW_LIMIT && stat_value == -HONOR_NARROW_LIMIT && stat_calls == 2);

  *unlock = 1 << HONOR_WIDE_RANGE_BIT;        // story unlocks the wide range
  assert(honor_limit() == HONOR_WIDE_LIMIT);
  honor_write(1000);
  assert(*honor == HONOR_WIDE_LIMIT && stat_value == HONOR_WIDE_LIMIT);
  honor_write(-1000);
  assert(*honor == -HONOR_WIDE_LIMIT && stat_value == -HONOR_WIDE_LIMIT);

  honor_write(0);
  assert(*honor == 0 && stat_value == 0);

  // an unloaded block must not be dereferenced or written
  table[0] = 0;
  const int before = stat_calls;
  honor_write(50);
  assert(stat_calls == before && *honor == 0);

  // package/call boundary: the stat write uses the HONOR_CURRENT hash and an {hash, 0} id
  table[0] = (uint64_t)(uintptr_t)(image + 0x1000);
  honor_write(35);
  assert(*honor == 35 && stat_value == 35);

  free(image);
  puts("honour global + stat tests passed");
  return 0;
}

void ui_title(const char *label) { (void)label; }
void ui_toggle(const char *label, int *state) { (void)label; (void)state; }
void ui_submenu(const char *label, void (*page)(void)) { (void)label; (void)page; }
void ui_action(const char *label, void (*fn)(void)) { (void)label; (void)fn; }
void ui_scroll_int(const char *label, int *val, int lo, int hi, int step) {
  (void)label; (void)val; (void)lo; (void)hi; (void)step;
}
void ui_scroll_opt(const char *label, int *idx, const char *const *opts, int count) {
  (void)label; (void)idx; (void)opts; (void)count;
}
void ui_scroll_opt_apply(const char *label, int *idx, const char *const *opts, int count,
                         void (*apply)(int), int id) {
  (void)label; (void)idx; (void)opts; (void)count; (void)apply; (void)id;
}
void ui_notify(const char *msg) { (void)msg; }

void config_save(void) {}
void config_delete(void) {}
void config_load(void) {}
