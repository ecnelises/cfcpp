/* cf-test
purpose = "Reject a value signature in a task error set."
clauses = ["task.class"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <execution>
using namespace std::execution;
using std::this_thread::sync_wait;
struct E {
  using error_types = completion_signatures<set_value_t(int)>;
};
static_assert(sizeof(task<int, E>) > 0); // cf-fail
int main() { return 42; }
