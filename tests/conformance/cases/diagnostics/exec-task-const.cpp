/* cf-test
purpose = "Reject a const object as a task result."
clauses = ["task.class"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <execution>
using namespace std::execution;
using std::this_thread::sync_wait;
static_assert(sizeof(task<const int>) > 0); // cf-fail
int main() { return 42; }
