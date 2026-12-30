// Probe RDTSCP before executing it. TSC offsets and AUX values can vary
// across cores, so the test checks the width and bounds of each transfer.
#include <intrin.h>
#ifdef PROVIDER
unsigned long long ticks(unsigned *aux) {
  return aux ? __rdtscp(aux) : __rdtsc();
}
#else
unsigned long long ticks(unsigned *);
int main() {
  if (!ticks(nullptr) || !__rdtsc())
    return 1;
  int cpu[4];
  __cpuid(cpu, static_cast<int>(0x80000000u));
  if (static_cast<unsigned>(cpu[0]) >= 0x80000001u) {
    __cpuid(cpu, static_cast<int>(0x80000001u));
    if (cpu[3] & (1 << 27)) {
      unsigned words[] = {11, 0, 67};
      if (!ticks(words + 1) || words[0] != 11 || words[2] != 67)
        return 2;
    }
  }
  return 42;
}
#endif
