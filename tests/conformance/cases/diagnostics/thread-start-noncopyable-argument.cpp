/* cf-test
purpose = "Reject copying a unique owner from an lvalue."
clauses = ["thread.thread.constr"]
mode = "diagnose"
code = "E.static_assert"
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
  int n = 0;
  P p(new int(42), D{&n});
  std::thread t([](P x) {}, p); // cf-fail
  t.join();
  return 42;
}
