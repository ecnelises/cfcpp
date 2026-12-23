/* cf-test
purpose = "Return the initial position when no repetitions are required"
clauses = ["alg.search"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
int main() {
  int a[] = {1};
  return std::search_n(a, a + 1, -2, 1) == a ? 42 : 0;
}
