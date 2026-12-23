/* cf-test
purpose = "Copy the pattern and shift tables when assigning another searcher"
clauses = ["func.search.bm"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  char a[] = "123", b[] = "321";
  std::boyer_moore_searcher f(a, a + 2), g(b, b + 2);
  auto h = f;
  g = h;
  return g(a, a + 3).first == a ? 42 : 0;
}
