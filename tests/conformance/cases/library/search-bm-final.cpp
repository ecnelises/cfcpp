/* cf-test
purpose = "Allow a match ending exactly at the supplied end iterator"
clauses = ["func.search.bm"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  char p[] = "xy", t[] = "yxy";
  std::boyer_moore_searcher<char *> s(p, p + 2);
  auto r = s(t, t + 3);
  return r.second == t + 3 && r.first == t + 1 ? 42 : 0;
}
