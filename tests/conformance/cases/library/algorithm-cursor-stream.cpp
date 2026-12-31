/* cf-test
purpose = "Copy exactly the requested values from an input stream, leaving the next value available for extraction."
clauses = ["alg.copy", "istream.iterator"]
hosted = true
mode = "run"
result = 42
*/
#include <algorithm>
#include <iterator>
#include <sstream>
int main() {
  std::istringstream stream("14 16 12");
  int out[3] = {0, 0, 7};
  auto last = std::copy_n(std::istream_iterator<int>(stream), 2, out);
  int next = 0;
  stream >> next;
  return last == out + 2 && out[2] == 7 ? out[0] + out[1] + next : 0;
}
