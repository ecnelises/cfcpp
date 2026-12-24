/* cf-test
purpose = "Wake a waiting initializer after a failed attempt."
clauses = ["stmt.dcl", "except.throw"]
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
    throw 2;
  }
  return 40;
}
int get() {
  static int n = make();
  return n;
}
int main() {
  int a = 0;
  std::thread t([&] {
    try {
      get();
    } catch (int e) {
      a = e;
    }
  });
  enter();
  int b = get();
  t.join();
  return get() == b && attempts == 2 ? a + b : 1;
}
