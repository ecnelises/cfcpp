/* cf-test
purpose = "Keep live continuations in separate threads independent, including after a scheduling point."
clauses = ["csetjmp.syn", "thread.thread.constr", "basic.stc.thread"]
mode = "run"
result = 42
hosted = true
*/
#include <csetjmp>
#include <thread>
thread_local std::jmp_buf env;
int work(int val) {
  volatile int n = 0;
  if (setjmp(env) == 0) {
    std::this_thread::yield();
    n = val;
    std::longjmp(env, 1);
  }
  return n;
}
int main() {
  int a = 0;
  std::thread worker([&] { a = work(21); });
  int b = work(21);
  worker.join();
  return a + b;
}
