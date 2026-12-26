#include <atomic>
#include <exception>
#include <thread>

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
#if defined(_MSC_VER) && !defined(__CFCPP__)
  // The MSVC CRT keeps a per-thread terminate handler.
  std::set_terminate(stop);
#endif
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
        if (shared.id != 42 || !std::current_exception())
          return arg;
#ifdef __CFCPP__
        // [propagation] permits copies. cfcpp retains the original.
        if (std::current_exception() != job.incoming)
          return arg;
#endif
      }
      auto restored = std::current_exception();
      if (!restored || restored == job.incoming)
        return arg;
#ifdef __CFCPP__
      if (restored != mine)
        return arg;
#endif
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
    std::thread handles[4];
    void *results[4]{};
    auto shared = std::make_exception_ptr(Value(42));
    for (int i = 0; i < 4; ++i) {
      jobs[i].incoming = shared;
      jobs[i].id = i;
      handles[i] = std::thread([&, i] { results[i] = run(&jobs[i]); });
    }
    for (auto &handle : handles)
      handle.join();
    for (int i = 0; i < 4; ++i) {
      if (results[i])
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
