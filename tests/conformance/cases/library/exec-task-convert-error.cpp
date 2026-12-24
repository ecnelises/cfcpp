/* cf-test
purpose = "Convert a yielded error to the unique matching type"
clauses = ["task.promise"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <exception>
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct E {
  using error_types =
      completion_signatures<set_error_t(int), set_error_t(std::exception_ptr)>;
};
task<int, E> f() {
  co_yield with_error{short(42)};
  co_return 1;
}
int main() {
  try {
    sync_wait(f());
  } catch (int n) {
    return n;
  }
  return 1;
}
