/* cf-test
purpose = "Accept an empty container in the classic and ranges overloads."
clauses = ["sort"]
mode = "run"
result = 42
*/
#include <algorithm>
#include <vector>
int main() {
  std::vector<int> v;
  std::sort(v.begin(), v.end());
  return std::ranges::sort(v) == v.end() ? 42 : 0;
}
