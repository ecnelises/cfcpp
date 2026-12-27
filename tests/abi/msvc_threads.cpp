// Each compiler contributes two thread-local destructors. Check the
// combined order on a loader-managed worker and on ordinary process exit.
struct Entry {
  int *log;
  int digit;
  ~Entry() { *log = *log * 10 + digit; }
};

#ifdef PROVIDER
int second(int *log) {
  thread_local Entry e{log, 2};
  return e.digit;
}
int fourth(int *log) {
  thread_local Entry e{log, 4};
  return e.digit;
}
#else
#include <cstdlib>
using Worker = unsigned long(__stdcall *)(void *);
extern "C" {
__declspec(dllimport) void *__stdcall CreateThread(
    void *, unsigned long long, Worker, void *, unsigned long, unsigned long *);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
__declspec(dllimport) int __stdcall CloseHandle(void *);
}
int second(int *);
int fourth(int *);
int main_log;
struct Check {
  ~Check() {
    if (main_log != 4321)
      std::_Exit(7);
  }
} check;

unsigned long __stdcall exercise(void *arg) {
  auto log = static_cast<int *>(arg);
  thread_local Entry first{log, 1};
  if (second(log) != 2)
    return 1;
  thread_local Entry third{log, 3};
  if (fourth(log) != 4 || first.digit != 1 || third.digit != 3)
    return 2;
  return 0;
}
int main() {
  if (exercise(&main_log) || main_log)
    return 3;
  for (int i = 0; i < 2; ++i) {
    int log = 0;
    auto worker = CreateThread(nullptr, 0, exercise, &log, 0, nullptr);
    if (!worker || WaitForSingleObject(worker, 10000) || !CloseHandle(worker))
      return 4;
    if (log != 4321 || main_log)
      return 5;
  }
  return 42;
}
#endif
