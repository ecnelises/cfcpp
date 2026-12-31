// Exercise the system unwinder on live cfcpp frames. The inline bridge
// is emitted by two translation units and must have one table entry.
#ifdef __CFCPP__
extern "C" int inspect();
extern "C" int large_frame(int, int, int, int, int, int);
extern "C" inline int bridge(int n) {
  volatile unsigned char page[8193];
  page[0] = n;
  page[8192] = 2;
  return large_frame(page[0], 1, 2, 3, 4, page[8192]);
}
#ifdef SECOND_UNIT
extern "C" int second(int n) { return bridge(n); }
#else
extern "C" int first(int n) { return bridge(n); }
extern "C" void empty_frame() {}
extern "C" int large_frame(int a, int b, int c, int d, int e, int f) {
  volatile unsigned char storage[532480];
  storage[0] = a + b + c;
  storage[532479] = d + e + f;
  return inspect() + storage[0] + storage[532479];
}
#endif
#else
#include <windows.h>

extern "C" int first(int);
extern "C" int second(int);
extern "C" int bridge(int);
extern "C" int large_frame(int, int, int, int, int, int);
extern "C" void empty_frame();

static DWORD64 outer;

// Advance one frame with no language handler. The control PC can also
// be at the start of a prologue or partway through the epilogue.
static bool step(CONTEXT &ctx, DWORD64 function = 0) {
  DWORD64 image = 0, frame = 0;
  auto entry = RtlLookupFunctionEntry(ctx.Rip, &image, nullptr);
  if (!entry || (function && image + entry->BeginAddress != function))
    return false;
  void *data = nullptr;
  RtlVirtualUnwind(UNW_FLAG_NHANDLER, image, ctx.Rip, entry, &ctx, &data,
                   &frame, nullptr);
  return true;
}

extern "C" __declspec(noinline) int inspect() {
  CONTEXT ctx;
  RtlCaptureContext(&ctx);
  if (!step(ctx))
    return -100;
  DWORD64 chain[] = {DWORD64(large_frame), DWORD64(bridge), outer};
  for (auto address : chain) {
    DWORD64 image = 0;
    auto entry = RtlLookupFunctionEntry(ctx.Rip, &image, nullptr);
    if (!entry || address != image + entry->BeginAddress)
      return -101;
    auto saved = reinterpret_cast<const DWORD64 *>(ctx.Rbp);
    auto caller = ctx;
    if (!step(caller, address) || caller.Rbp != saved[0] ||
        caller.Rip != saved[1] || caller.Rsp != ctx.Rbp + 16)
      return -102;
    // Just after push rbp, and again at pop rbp, only the saved register
    // remains on the stack. Both unwinds must recover the same caller.
    DWORD64 positions[] = {address + 1, image + entry->EndAddress - 2};
    for (auto pc : positions) {
      auto partial = ctx;
      partial.Rip = pc;
      partial.Rsp = ctx.Rbp;
      if (!step(partial, address) || partial.Rip != caller.Rip ||
          partial.Rbp != caller.Rbp || partial.Rsp != caller.Rsp)
        return -103;
    }
    ctx = caller;
  }
  return 1;
}

// The IR fixture keeps five live integer arguments in RBX and R12-R15.
// Inspect each partial push/pop state in addition to the live call site.
extern "C" DWORD64 keep_arguments(DWORD64, DWORD64, DWORD64, DWORD64, DWORD64);
extern "C" __declspec(noinline) DWORD64 inspect_saved() {
  CONTEXT live;
  RtlCaptureContext(&live);
  if (!step(live))
    return 0;
  DWORD64 address = DWORD64(keep_arguments), image = 0;
  auto entry = RtlLookupFunctionEntry(live.Rip, &image, nullptr);
  if (!entry || address != image + entry->BeginAddress)
    return 0;
  auto saved = reinterpret_cast<const DWORD64 *>(live.Rbp);
  DWORD64 CONTEXT::*regs[] = {&CONTEXT::Rbx, &CONTEXT::R12, &CONTEXT::R13,
                              &CONTEXT::R14, &CONTEXT::R15};
  auto check = [&](CONTEXT ctx, int count) {
    for (int i = 0; i < count; ++i)
      ctx.*regs[i] = ~saved[-1 - i];
    if (!step(ctx, address) || ctx.Rbp != saved[0] || ctx.Rip != saved[1] ||
        ctx.Rsp != live.Rbp + 16)
      return false;
    for (int i = 0; i < count; ++i)
      if (ctx.*regs[i] != saved[-1 - i])
        return false;
    return true;
  };
  if (!check(live, 5))
    return 0;
  for (int n = 1; n <= 5; ++n) {
    CONTEXT partial = live;
    partial.Rsp = live.Rbp - 8 * n;
    partial.Rip = address + 3 + 2 * n;
    if (!check(partial, n))
      return 0;
    partial.Rip = image + entry->EndAddress - (1 + 2 * n);
    if (!check(partial, n))
      return 0;
  }
  return 7;
}

int main() {
  DWORD64 image = 0;
  auto entry = RtlLookupFunctionEntry(DWORD64(empty_frame), &image, nullptr);
  if (!entry || image + entry->BeginAddress != DWORD64(empty_frame))
    return 1;
  if (keep_arguments(1, 2, 3, 4, 5) != 52)
    return 4;
  outer = DWORD64(first);
  if (first(29) != 42)
    return 2;
  outer = DWORD64(second);
  return second(29);
}
#endif
