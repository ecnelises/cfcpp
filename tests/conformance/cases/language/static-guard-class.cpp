/* cf-test
purpose = "Publish all subobjects to threads that reach the declaration concurrently."
clauses = ["stmt.dcl", "class.base.init"]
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
struct X {
  int a, b;
  X() : a(40) {
    ++attempts;
    rendezvous();
    b = 2;
  }
  ~X() { a = 0; }
};
X &get() {
  static X x;
  return x;
}
int main() {
  X *a = nullptr;
  std::thread t([&] { a = &get(); });
  enter();
  X &b = get();
  int n = b.a + b.b;
  t.join();
  return a == &b && attempts == 1 ? n : 1;
}
