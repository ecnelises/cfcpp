/* cf-test
purpose = "Do not deduce a queue from a scalar."
clauses = ["queue.defn","over.match.class.deduct"]
mode = "diagnose"
code = "E.template.deduction"
*/
#include <queue>
#include <stack>
#include <type_traits>
#include <deque>
#include <functional>
#include <utility>
#include <vector>
#include <memory>
int main() { std::queue bad(42); } // cf-fail
