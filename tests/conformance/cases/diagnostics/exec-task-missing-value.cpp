/* cf-test
purpose = "Require a value in a nonvoid task return."
clauses = ["task.promise"]
mode = "diagnose"
code = "E.lookup.member"
years = [26]
*/
#include <execution>
using namespace std::execution;
using std::this_thread::sync_wait;
task<int> f() { co_return; } // cf-fail
int main() { return 42; }
