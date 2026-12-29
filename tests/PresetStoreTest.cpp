#include "infra/state/PresetStore.h"

#include <cassert>
#include <cstdio>
#include <iostream>
#include <string>

int main() {
  PresetStore store;
  const bool opened = store.open(":memory:");

#if USE_SQLITE
  assert(opened);
  assert(store.listPresets().empty());

  // Binary blob with embedded NUL bytes round-trips intact.
  const std::string binaryBlob("abc\0def\xff", 8);
  assert(store.savePreset("Warm Trim", binaryBlob));

  std::string loaded;
  assert(store.loadPreset("Warm Trim", loaded));
  assert(loaded == binaryBlob);

  // Empty blobs satisfy NOT NULL and load without UB.
  assert(store.savePreset("Empty Preset", ""));
  loaded = "stale";
  assert(store.loadPreset("Empty Preset", loaded));
  assert(loaded.empty());

  // Move semantics preserve the live handle safely without double-free.
  PresetStore moved(std::move(store));
  assert(!store.loadPreset("Warm Trim", loaded));
  assert(moved.listPresets().size() == 2);

  assert(moved.deletePreset("Empty Preset"));
  assert(!moved.loadPreset("Empty Preset", loaded));
  assert(moved.listPresets().size() == 1);
  moved.close();
  std::cout << "PresetStoreTest (USE_SQLITE=1): PASS\n";
#else
  assert(!opened);
  std::string loaded = "untouched";
  assert(!store.savePreset("Warm Trim", "data"));
  assert(!store.loadPreset("Warm Trim", loaded));
  assert(loaded == "untouched");
  assert(store.listPresets().empty());
  std::cout << "PresetStoreTest (USE_SQLITE=0): PASS\n";
#endif

  return 0;
}
