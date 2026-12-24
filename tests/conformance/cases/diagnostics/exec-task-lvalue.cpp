/* cf-test
purpose = "Require a task to be consumed as an rvalue."
clauses = ["task.members"]
mode = "diagnose"
code = "E.overload.none"
years = [26]
*/
#include <execution>
using namespace std::execution;
using std::this_thread::sync_wait;
task<int> f() { co_return 42; }
int main() {
  auto t = f();
  sync_wait(t); // cf-fail
}
