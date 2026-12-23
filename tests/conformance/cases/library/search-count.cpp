/* cf-test
purpose = "Discard an interrupted run before finding consecutive equal values"
clauses = ["alg.search"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
int main() {
  int a[] = {7, 7, 8, 7, 7, 7, 4};
  return std::search_n(a, a + 7, 3, 7) == a + 3 ? 42 : 0;
}
