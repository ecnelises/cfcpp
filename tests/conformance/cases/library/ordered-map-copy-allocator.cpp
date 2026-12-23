/* cf-test
purpose = "Copy-deduce a map using a selected allocator."
clauses = ["map.cons","over.match.class.deduct"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> a{{2, 42}};
  std::map b(a, a.get_allocator());
  return b.at(2);
}
