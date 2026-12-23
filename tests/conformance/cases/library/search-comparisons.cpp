/* cf-test
purpose = "Call the repetition predicate at most once per input element"
clauses = ["alg.search"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
int main() {
  int a[] = {4, 5, 2, 2, 1, 2, 3, 2, 2, 4, 2, 2, 2};
  int calls = 0;
  auto eq = [&](int i, int j) {
    ++calls;
    return i == j;
  };
  auto r = std::search_n(a, a + 13, 3, 2, eq);
  return calls <= 13 && r == a + 10 ? 42 : 0;
}
