#include <atomic>
#include <barrier>
#include <execution>
#include <memory>
#include <stop_token>
#include <thread>
#include <tuple>
#include <utility>

using namespace std::execution;
using std::this_thread::sync_wait;

struct Worker {
  run_loop loop;
  std::thread thread;
  Worker() : thread([this] { loop.run(); }) {}
  ~Worker() {
    loop.finish();
    thread.join();
  }
  auto scheduler() { return loop.get_scheduler(); }
};

constexpr int iterations = 1024;

struct Counts {
  std::atomic<int> live{0};
  std::atomic<int> made{0};
};

template <class T> struct Alloc {
  using value_type = T;
  Counts *counts;
  explicit Alloc(Counts &c) noexcept : counts(&c) {}
  template <class U> Alloc(const Alloc<U> &a) noexcept : counts(a.counts) {}
  T *allocate(std::size_t n) {
    auto p = std::allocator<T>{}.allocate(n);
    ++counts->made;
    ++counts->live;
    return p;
  }
  void deallocate(T *p, std::size_t n) noexcept {
    --counts->live;
    std::allocator<T>{}.deallocate(p, n);
  }
  template <class U> bool operator==(const Alloc<U> &a) const noexcept {
    return counts == a.counts;
  }
};

struct Receiver {
  using receiver_concept = receiver_tag;
  std::inplace_stop_token token;
  std::atomic<int> *score;
  auto get_env() const noexcept { return prop{std::get_stop_token, token}; }
  void set_value(int n) && noexcept { *score += n; }
  void set_stopped() && noexcept { ++*score; }
};

bool race(Worker &a, Worker &b) {
  Counts counts;
  auto e = prop{std::get_allocator, Alloc<int>(counts)};
  for (int i = 0; i != iterations; ++i) {
    simple_counting_scope s;
    std::inplace_stop_source stop;
    std::atomic<int> score{0};
    auto f = spawn_future(schedule(a.scheduler()) |
                              then([]() noexcept { return 1; }),
                          s.get_token(), e);
    auto op = connect(std::move(f), Receiver{stop.get_token(), &score});
    spawn(schedule(b.scheduler()) |
              then([&stop]() noexcept { stop.request_stop(); }),
          s.get_token(), e);
    start(op);
    sync_wait(s.join());
    if (score.load() != 1 || counts.live.load() != 0)
      return false;
  }
  return counts.made.load() == 2 * iterations;
}

bool producers(Worker &a) {
  std::atomic<int> score{0};
  counting_scope s;
  auto post = [&] {
    for (int i = 0; i != iterations; ++i) {
      spawn(schedule(a.scheduler()) | then([&score]() noexcept { ++score; }),
            s.get_token());
    }
  };
  std::thread first(post);
  std::thread second(post);
  post();
  first.join();
  second.join();
  s.close();
  sync_wait(s.join());
  return score.load() == 3 * iterations;
}

bool combine(Worker &a, Worker &b) {
  std::barrier gate(2);
  auto submit = [&](Worker &w, int value, bool fail) {
    return schedule(w.scheduler()) | then([value, fail, &gate] {
             gate.arrive_and_wait();
             if (fail)
               throw value;
             return value;
           });
  };
  for (int i = 0; i != iterations; ++i) {
    bool fail = i % 2;
    try {
      auto r = sync_wait(when_all(submit(a, i, fail), submit(b, -i, fail)));
      if (fail || !r || std::get<0>(*r) != i || std::get<1>(*r) != -i)
        return false;
    } catch (int n) {
      if (!fail || (n != i && n != -i))
        return false;
    }
  }
  return true;
}

int main() {
  Worker a, b;
  if (!race(a, b))
    return 1;
  if (!producers(a))
    return 2;
  if (!combine(a, b))
    return 3;
}
