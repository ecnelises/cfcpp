/* cf-test
purpose = "Preserve values across shrink requests and value-initialize resized elements."
clauses = ["deque.capacity"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int main() {
  std::deque<int> d;
  d.resize(140, 7);
  d.resize(1);
  d.shrink_to_fit();
  d.push_front(35);
  int n = d[0] + d[1];
  d.clear();
  d.shrink_to_fit();
  d.resize(7);
  return d[0] == 0 && d[6] == 0 ? n : 1;
}
