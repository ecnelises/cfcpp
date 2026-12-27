#include <windows.h>

// Verify that discarding unrelated COMDATs kept the entry associated
// with the weak definition, even if its section number exceeds 65535.
extern "C" int answer();
int main() {
  int value = answer();
  if (value == 17)
    return value; // The strong replacement can be a leaf.
  auto pc = DWORD64(answer);
  DWORD64 image = 0;
  auto entry = RtlLookupFunctionEntry(pc, &image, nullptr);
  if (!entry || image + entry->BeginAddress != pc || !entry->UnwindData)
    return 1;
  return value;
}
