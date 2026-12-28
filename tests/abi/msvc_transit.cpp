// MSVC owns the exception, the catch and both cleanups. Walk two passive
// cfcpp frames in between, including a probed large allocation and stack args.
#ifdef DLL_TEST
#ifdef __CFCPP__
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif
#else
#define API
#endif

using Callback = int (*)(int, double, int *, int, long long, float, int);
extern "C" API int transit(Callback, int *, int);

#ifdef __CFCPP__
extern "C" int relay(Callback, int *, int, double, int, long long, float);
#ifdef SECOND_UNIT
extern "C" int relay(Callback call, int *trace, int mode, double scale,
                     int extra, long long wide, float last) {
  alignas(64) volatile unsigned char page[532481];
  page[0] = extra;
  page[532480] = 2;
  int result = call(page[0] + 3, scale, trace, page[532480], wide, last, mode);
  *trace = *trace * 10 + 3;
  return result + page[0] + page[532480];
}
#else
extern "C" API int transit(Callback call, int *trace, int mode) {
  alignas(32) volatile int page[2049];
  page[0] = 4;
  page[2048] = 5;
  int result = relay(call, trace, mode, 1.25, page[0], 0x123456789LL, 3.5f);
  *trace = *trace * 10 + 4;
  return result + page[0] + page[2048];
}
#endif
#else
struct Fault {
  long long value;
  int code;
};

struct Guard {
  int &trace;
  int digit;
  ~Guard() { trace = trace * 10 + digit; }
};

__declspec(noinline) int invoke(int n, double scale, int *trace, int extra,
                                long long wide, float last, int mode) {
  Guard inner{*trace, 2};
  if (n != 7 || scale != 1.25 || extra != 2 || wide != 0x123456789LL ||
      last != 3.5f)
    throw 'x';
  *trace = 1;
  if (mode == 1)
    throw Fault{wide, n + extra};
  if (mode == 2)
    throw 42;
  return 27;
}

__declspec(noinline) bool check(int mode) {
  int trace = 0;
  try {
    Guard outer{trace, 5};
    if (transit(invoke, &trace, mode) != 42 || mode)
      return false;
  } catch (const Fault &e) {
    return mode == 1 && trace == 125 && e.value == 0x123456789LL && e.code == 9;
  } catch (int n) {
    return mode == 2 && trace == 125 && n == 42;
  } catch (...) {
    return false;
  }
  return trace == 12345;
}

int main() { return check(0) && check(1) && check(2) && check(0) ? 42 : 1; }
#endif
