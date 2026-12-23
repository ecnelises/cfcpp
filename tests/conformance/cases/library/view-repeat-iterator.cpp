/* cf-test
purpose = "Dereference and indexing all positions name a single object"
clauses = ["range.repeat.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  auto v = std::views::repeat(40, 3);
  auto i = v.begin();
  auto j = v.end();
  return i < j && &i[1] == &*i ? *i + (--j - i) : 0;
}
