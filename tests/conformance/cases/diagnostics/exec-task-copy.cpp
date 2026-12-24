/* cf-test
purpose = "Reject copying a task."
clauses = ["task.members"]
mode = "diagnose"
code = "E.copy.deleted"
years = [26]
*/
#include <execution>
using namespace std::execution;
using std::this_thread::sync_wait;
task<int> f() { co_return 42; }
int main() {
  auto t = f();
  auto u = t; // cf-fail
}
