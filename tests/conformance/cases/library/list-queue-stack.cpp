/* cf-test
purpose = "Back both sequence adaptors with list nodes."
clauses = ["list.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <memory>
#include <queue>
#include <stack>
int main() {
  std::queue<int, std::list<int>> q;
  std::stack<int, std::list<int>> s;
  q.push(20);
  q.push(11);
  s.push(1);
  s.push(22);
  return q.front() + s.top();
}
