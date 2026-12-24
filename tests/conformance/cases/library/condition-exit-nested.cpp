/* cf-test
purpose = "Schedule a second notification from a thread-local destructor."
clauses = ["thread.condition.nonmember", "basic.stc.thread"]
mode = "run"
result = 42
hosted = true
*/
#include <condition_variable>
#include <thread>
struct Finish {
  std::mutex *m;
  std::condition_variable *cv;
  int *n;
  ~Finish() {
    std::unique_lock hold(*m);
    *n = 42;
    std::notify_all_at_thread_exit(*cv, std::move(hold));
  }
};
struct First {
  int *n;
  ~First() { *n = 20; }
};
int main() {
  std::condition_variable cv1, cv2;
  std::mutex m1, m2;
  int n1 = 0, n2 = 0;
  std::unique_lock hold(m2);
  std::thread worker([&] {
    static thread_local First first{&n1};
    static thread_local Finish last{&m2, &cv2, &n2};
    (void)first;
    (void)last;
    std::unique_lock l(m1);
    std::notify_all_at_thread_exit(cv1, std::move(l));
  });
  cv2.wait(hold, [&] { return n2 != 0; });
  worker.join();
  std::unique_lock check(m1);
  return n1 == 20 ? n2 : 0;
}
