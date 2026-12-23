/* cf-test
purpose = "Compare mapped values in equivalent-key insertion order."
clauses = ["multimap.overview","associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::multimap<int, int> a{{1, 20}, {1, 22}}, b{{1, 22}, {1, 20}};
  return a < b && a != b && b == b ? 42 : 0;
}
