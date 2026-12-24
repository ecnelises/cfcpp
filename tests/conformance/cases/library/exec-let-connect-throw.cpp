/* cf-test
purpose = "Propagate an exception from connecting the second operation"
clauses = ["exec.let", "exec.connect"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct Op {
  using operation_state_concept = operation_state_tag;
  void start() noexcept {}
};
struct S {
  using sender_concept = sender_tag;
  template <class> static consteval auto get_completion_signatures() {
    return completion_signatures<set_value_t(int)>{};
  }
  template <class R> Op connect(R) { throw 42; }
};
int main() {
  try {
    sync_wait(just() | let_value([]() { return S{}; }));
  } catch (int e) {
    return e;
  }
  return 0;
}
