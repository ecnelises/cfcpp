/* cf-test
purpose = "Keep separate guards for block thread-local variables."
clauses = ["stmt.dcl", "basic.stc.thread"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <thread>
std::atomic<bool> building{false};
std::atomic<bool> competing{false};
std::atomic<int> attempts{0};
void rendezvous() {
  building = true;
  while (!competing.load())
    std::this_thread::yield();
  for (int i = 0; i < 5; ++i)
    std::this_thread::yield();
}
void enter() {
  while (!building.load())
    std::this_thread::yield();
  competing = true;
}
int make() {
  if (++attempts == 1) {
    rendezvous();
    return 40;
  }
  return 2;
}
int get() {
  static thread_local int n = make();
  return n;
}
int main() {
  int a = 0;
  std::thread t([&] { a = get(); });
  enter();
  int b = get();
  t.join();
  return get() == b && attempts == 2 ? a + b : 1;
}
