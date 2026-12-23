#include <atomic>
#include <exception>

using thread_t = unsigned long;
#if defined(__CFCPP__)
extern "C" int pthread_create(thread_t *, const void *, void *(*)(void *),
                              void *);
extern "C" int pthread_join(thread_t, void **);
#else
#include <pthread.h>
#endif
std::atomic<int> live;
struct Value {
  int id;
  explicit Value(int i) : id(i) { live.fetch_add(1); }
  Value(const Value &p) : Value(p.id) {}
  ~Value() { live.fetch_sub(1); }
};
struct Count {
  bool &ok;
  ~Count() {
    if (std::uncaught_exceptions() != 1)
      ok = false;
  }
};
void stop() {}
struct Work {
  int id;
  std::exception_ptr incoming, outgoing;
};
void *run(void *arg) {
  auto &job = *static_cast<Work *>(arg);
  if (std::get_terminate() != stop || std::current_exception())
    return arg;
  bool ok = true;
  for (int i = 0; i < 256; ++i) {
    try {
      Count check{ok};
      throw Value(job.id);
    } catch (const Value &v) {
      if (!ok || v.id != job.id || std::uncaught_exceptions())
        return arg;
      auto mine = std::current_exception();
      if (!mine || mine == job.incoming)
        return arg;
      try {
        std::rethrow_exception(job.incoming);
      } catch (const Value &shared) {
        if (shared.id != 42 || std::current_exception() != job.incoming)
          return arg;
      }
      if (std::current_exception() != mine)
        return arg;
      job.outgoing = mine;
    }
    if (std::current_exception() || std::uncaught_exceptions())
      return arg;
  }
  return nullptr;
}
int main() {
  auto previous = std::set_terminate(stop);
  {
    Work jobs[4]{};
    thread_t handles[4];
    auto shared = std::make_exception_ptr(Value(42));
    for (int i = 0; i < 4; ++i) {
      jobs[i].incoming = shared;
      jobs[i].id = i;
      if (pthread_create(&handles[i], nullptr, run, &jobs[i]))
        return 1;
    }
    for (int i = 0; i < 4; ++i) {
      void *status;
      if (pthread_join(handles[i], &status) || status)
        return 2;
      if (!jobs[i].outgoing)
        return 3;
      try {
        std::rethrow_exception(jobs[i].outgoing);
      } catch (const Value &v) {
        if (v.id != i)
          return 4;
      }
    }
    if (live.load() != 5)
      return 5;
  }
  std::set_terminate(previous);
  return live.load() == 0 ? 0 : 6;
}
