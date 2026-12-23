/* cf-test
purpose = "Joining observes thread-local destruction while errno and object instances stay independent."
clauses = ["thread.thread.member", "thread.thread.this", "basic.stc.thread"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <cerrno>
#include <thread>
std::atomic<int> count = 0;
std::atomic<bool> start = false;
struct Record {
  int mark = 0;
  ~Record() { count.fetch_add(mark); }
};
thread_local Record log;
int main() {
  auto job = [](int n) {
    errno = n;
    log.mark = n;
    while (!start.load())
      std::this_thread::yield();
    if (errno != n || log.mark != n)
      count.store(-100);
  };
  errno = 2;
  std::thread a(job, 20), b(job, 22);
  if (a.get_id() == b.get_id())
    return 1;
  start = true;
  a.join();
  b.join();
  return errno == 2 && log.mark == 0 ? count.load() : 3;
}
