/* cf-test
purpose = "Exclude two integers from priority queue iterator construction."
clauses = ["container.adaptors.general","priqueue.cons"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <queue>
#include <stack>
#include <type_traits>
#include <deque>
#include <functional>
#include <utility>
#include <vector>
#include <memory>
int main() { std::priority_queue<int> p(1, 2); } // cf-fail
