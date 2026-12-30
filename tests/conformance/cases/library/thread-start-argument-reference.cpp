/* cf-test
purpose = "Pass a stored owner by rvalue reference and destroy it after return."
clauses = ["thread.thread.constr"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <thread>
#include <utility>
struct D {
  int *count;
  void operator()(int *p) const {
    ++*count;
    delete p;
  }
};
using P = std::unique_ptr<int, D>;
int main() {
  int d = 0, x = 0;
  P a(new int(41), D{&d});
  std::thread t([&](P &&p) { x = *p; }, std::move(a));
  t.join();
  return !a && d == 1 ? x + d : 0;
}
