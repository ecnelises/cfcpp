/* cf-test
purpose = "Reject an array as a task result."
clauses = ["task.class"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <execution>
using namespace std::execution;
using std::this_thread::sync_wait;
static_assert(sizeof(task<int[3]>) > 0); // cf-fail
int main() { return 42; }
