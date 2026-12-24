/* cf-test
purpose = "Convert a throwing query into an exception pointer"
clauses = ["exec.read.env", "exec.set.error"]
mode = "run"
result = 42
years = [26]
*/
#include <exception>
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct Q {
  int operator()(const auto &) const { throw 42; }
};
struct T {
  using receiver_concept = receiver_tag;
  int *p;
  void set_value(int) && noexcept {}
  void set_error(std::exception_ptr e) && noexcept {
    try {
      std::rethrow_exception(e);
    } catch (int n) {
      *p = n;
    }
  }
};
int main() {
  int n = 0;
  auto op = connect(read_env(Q{}), T{&n});
  start(op);
  return n;
}
