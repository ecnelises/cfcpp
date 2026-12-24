/* cf-test
purpose = "Require a unique conversion for a yielded task error."
clauses = ["task.promise"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <execution>
using namespace std::execution;
using std::this_thread::sync_wait;
struct E {
  using error_types =
      completion_signatures<set_error_t(long), set_error_t(int)>;
};
task<int, E> f() {
  co_yield with_error{short(1)}; // cf-fail
  co_return 0;
}
int main() { return 42; }
