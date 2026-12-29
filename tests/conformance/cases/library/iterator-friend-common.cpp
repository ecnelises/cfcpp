/* cf-test
purpose = "Converting a common iterator and assigning it again preserve its iterator alternative."
clauses = ["temp.friend", "common.iter.const", "common.iter.access"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
constexpr int test() {
  using End = std::unreachable_sentinel_t;
  using A = std::common_iterator<int *, End>;
  using B = std::common_iterator<const int *, End>;
  int values[]{24, 18};
  A a(values);
  B b(a);
  int first = *b;
  ++a;
  b = a;
  return first + *b;
}
static_assert(test() == 42);
int main() { return test(); }
