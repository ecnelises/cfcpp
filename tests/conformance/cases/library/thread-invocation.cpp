/* cf-test
purpose = "Unwrap a reference and transfer a move-only argument to a function pointer."
clauses = ["thread.thread.constr", "func.invoke"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>

#include <functional>
#include <memory>
void add(int &out, std::unique_ptr<int> arg) { out += *arg; }
int main() {
  int x = 12;
  std::thread a(add, std::ref(x), std::make_unique<int>(30));
  a.join();
  return x;
}
