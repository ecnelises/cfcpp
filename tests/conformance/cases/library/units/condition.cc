#include <condition_variable>
struct Entry {
  int *p;
  ~Entry() { *p = 42; }
};
void later(std::condition_variable &cv, std::mutex &m, int &n) {
  std::unique_lock lock(m);
  static thread_local Entry e{&n};
  (void)e;
  std::notify_all_at_thread_exit(cv, std::move(lock));
}
