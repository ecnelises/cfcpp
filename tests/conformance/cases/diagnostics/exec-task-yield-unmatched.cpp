/* cf-test
purpose = "Reject an error outside the task error set."
clauses = ["task.promise"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <execution>
using namespace std::execution;
using std::this_thread::sync_wait;
task<int> f() {
  co_yield with_error{42}; // cf-fail
  co_return 0;
}
int main() { return 42; }
