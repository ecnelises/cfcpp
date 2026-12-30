/* cf-test
purpose = "Pass an owning argument through a member function pointer invocation."
clauses = ["thread.thread.constr"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <thread>
#include <utility>
struct X {
  int k;
  void add(std::unique_ptr<int> p) { k += *p; }
};
int main() {
  X x{40};
  std::thread t(&X::add, &x, std::make_unique<int>(2));
  t.join();
  return x.k;
}
