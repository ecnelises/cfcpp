/* cf-test
purpose = "Deliver a custom error with co_yield"
clauses = ["task.promise"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct E {
  using error_types = completion_signatures<set_error_t(int)>;
};
task<int, E> f() {
  co_yield with_error{42};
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
