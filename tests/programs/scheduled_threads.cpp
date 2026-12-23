#include <atomic>
#include <cerrno>
#include <cstdarg>
extern "C" int pthread_create(unsigned long *, const void *, void *(*)(void *),
                              void *);
extern "C" int pthread_join(unsigned long, void **);
extern "C" unsigned long pthread_self();
extern "C" int sched_yield();
thread_local int name = 0;
std::atomic<int> active;
int sum(int n, ...) {
  std::va_list args;
  va_start(args, n);
  int result = 0;
  for (int i = 0; i < n; ++i) {
    sched_yield();
    result += va_arg(args, int);
  }
  va_end(args);
  return result;
}
void *work(void *p) {
  if (name || errno || pthread_self() == *static_cast<unsigned long *>(p))
    return p;
  errno = 14;
  name = 3;
  active = 1;
  while (active.load() != 2)
    ;
  return sum(3, 5, 9, 20) == 34 && name == 3 && errno == 14 ? nullptr : p;
}
int main() {
  unsigned long t, me = pthread_self();
  errno = 3;
  name = 19;
  if (pthread_create(&t, nullptr, work, &me))
    return 1;
  while (!active.load())
    ;
  active = 2;
  int a = sum(3, 12, 21, 9);
  void *p;
  if (pthread_join(t, &p) || p || name != 19 || errno != 3)
    return 2;
  return a;
}
