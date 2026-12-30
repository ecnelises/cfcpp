#include <intrin.h>
#ifdef TEST_CONTENTION
#include <thread>

static volatile long counter = 0;
static long before[2][4000];

static void add(int which) {
  for (int i = 0; i < 4000; ++i)
    before[which][i] = _InterlockedExchangeAdd(&counter, 1);
}

static bool contention() {
  std::thread left(add, 0), right(add, 1);
  left.join();
  right.join();
  if (counter != 8000)
    return false;
  bool seen[8000] = {};
  for (auto &row : before)
    for (long old : row) {
      if (old < 0 || old >= 8000 || seen[old])
        return false;
      seen[old] = true;
    }
  return true;
}
#endif

#define CHECK_RMW(T, S)                                                        \
  {                                                                            \
    volatile T n = 4;                                                          \
    if (_InterlockedExchangeAdd##S(&n, 3) != 4 || n != 7)                      \
      return 1;                                                                \
    if (_InterlockedCompareExchange##S(&n, 19, 3) != 7 || n != 7)              \
      return 2;                                                                \
    if (_InterlockedCompareExchange##S(&n, 15, 7) != 7 || n != 15)             \
      return 3;                                                                \
    if (_InterlockedAnd##S(&n, 9) != 15 || n != 9)                             \
      return 4;                                                                \
    if (_InterlockedOr##S(&n, 6) != 9 || n != 15)                              \
      return 5;                                                                \
    if (_InterlockedXor##S(&n, 14) != 15 || n != 1)                            \
      return 6;                                                                \
    if (_InterlockedExchange##S(&n, 5) != 1 || n != 5)                         \
      return 7;                                                                \
  }

#define CHECK_ISO(T, S)                                                        \
  {                                                                            \
    volatile T value = 0;                                                      \
    __iso_volatile_store##S(&value, 42);                                       \
    _ReadWriteBarrier();                                                       \
    if (__iso_volatile_load##S(&value) != 42)                                  \
      return 8;                                                                \
  }

int main() {
  CHECK_RMW(char, 8)
  CHECK_RMW(short, 16)
  CHECK_RMW(long, )
  CHECK_RMW(long long, 64)
  CHECK_ISO(char, 8)
  CHECK_ISO(short, 16)
  CHECK_ISO(int, 32)
  CHECK_ISO(long long, 64)
  volatile short small = 32767;
  if (_InterlockedIncrement16(&small) != -32768 ||
      _InterlockedDecrement16(&small) != 32767)
    return 9;
  volatile long pair[] = {41, 0};
  int i = 0;
  if (_InterlockedIncrement(&pair[i++]) != 42 || i != 1 ||
      _InterlockedDecrement(pair) != 41)
    return 10;
  volatile long long large = 1LL << 40;
  if (_InterlockedIncrement64(&large) != (1LL << 40) + 1 ||
      _InterlockedDecrement64(&large) != (1LL << 40))
    return 11;
  int a = 41, b = 42;
  void *volatile ptr = &a;
  if (_InterlockedCompareExchangePointer(&ptr, &b, nullptr) != &a || ptr != &a)
    return 12;
  if (_InterlockedCompareExchangePointer(&ptr, nullptr, &a) != &a || ptr)
    return 13;
  _WriteBarrier();
  if (_InterlockedExchangePointer(&ptr, &b) || ptr != &b)
    return 14;
  _ReadBarrier();
#ifdef TEST_CONTENTION
  if (!contention())
    return 15;
#endif
  return *static_cast<int *>(ptr);
}
