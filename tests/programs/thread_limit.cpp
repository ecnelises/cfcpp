#include <atomic>
#include <system_error>
#include <thread>

std::atomic<int> live(0), calls(0);

struct Job {
  Job() { ++live; }
  Job(const Job &) { ++live; }
  ~Job() { --live; }
  void operator()() { ++calls; }
};

int main() {
  std::thread workers[127];
  Job job;
  for (int i = 0; i < 127; ++i)
    workers[i] = std::thread(job);
  bool failed = false;
  try {
    std::thread extra(job);
    extra.join();
  } catch (const std::system_error &e) {
    failed = e.code() == std::errc::resource_unavailable_try_again;
  }
  for (auto &t : workers)
    t.join();
  if (!failed || live.load() != 1 || calls.load() != 127)
    return 1;
  std::thread retry(job);
  retry.join();
  return live.load() == 1 && calls.load() == 128 ? 42 : 2;
}
