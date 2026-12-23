/* cf-test
purpose = "Check the size, endpoints and capacity of a default deque."
clauses = ["deque.cons","deque.capacity"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int main() {
  std::deque<int> d;
  return d.empty() && d.begin() == d.end() && d.max_size() > 0 ? 42 : 1;
}
