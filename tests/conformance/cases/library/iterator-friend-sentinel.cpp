/* cf-test
purpose = "Converting a move sentinel copies the stored endpoint and assignment replaces it."
clauses = ["temp.friend", "move.sentinel"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
constexpr int test() {
  int values[]{42};
  std::move_sentinel<int *> a(values);
  std::move_sentinel<const int *> b(a);
  auto first = b.base();
  a = std::move_sentinel<int *>(values + 1);
  b = a;
  return b.base() == first + 1 ? *first : 0;
}
static_assert(test() == 42);
int main() { return test(); }
