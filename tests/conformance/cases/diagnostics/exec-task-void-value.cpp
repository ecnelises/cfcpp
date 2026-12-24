/* cf-test
purpose = "Reject a value returned from a void task."
clauses = ["task.promise"]
mode = "diagnose"
code = "E.lookup.member"
years = [26]
*/
#include <execution>
using namespace std::execution;
using std::this_thread::sync_wait;
task<> f() { co_return 42; } // cf-fail
int main() { return 42; }
