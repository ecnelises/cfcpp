/* cf-test
purpose = "Distinguish a wait cycle involving two guards from recursive initialization."
clauses = ["stmt.dcl"]
mode = "vm-policy"
code = "E.vm.deadlock"
*/
#include <atomic>
#include <thread>
std::atomic<int> count;
int left();
int right();
int make(bool side) {
  ++count;
  while (count.load() != 2)
    std::this_thread::yield();
  return side ? left() : right();
}
int left() {
  static int x = make(false); // cf-fail
  return x;
}
int right() {
  static int x = make(true);
  return x;
}
int main() {
  std::thread t(left);
  right();
  t.join();
}
