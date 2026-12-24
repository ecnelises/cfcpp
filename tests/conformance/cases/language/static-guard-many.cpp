/* cf-test
purpose = "Wake all concurrent callers with the same initialized value."
clauses = ["stmt.dcl"]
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
  ++attempts;
  rendezvous();
  return 14;
}
int get() {
  static int n = make();
  return n;
}
int main() {
  int a = 0, b = 0;
  std::thread x([&] { a = get(); });
  while (!building.load())
    std::this_thread::yield();
  std::thread y([&] { b = get(); });
  enter();
  int c = get();
  x.join();
  y.join();
  return attempts == 1 ? a + b + c : 1;
}
