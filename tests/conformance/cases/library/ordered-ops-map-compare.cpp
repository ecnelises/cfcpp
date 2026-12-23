/* cf-test
purpose = "Use mapped values in lexicographic comparison."
clauses = ["map.overview","associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> a{{1, 20}, {2, 22}}, b{{2, 22}, {1, 19}};
  return a > b && a != b && a == a && (b <=> a) < 0 ? 42 : 1;
}
