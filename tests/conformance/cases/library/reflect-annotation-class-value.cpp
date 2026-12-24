/* cf-test
purpose = "Extract structural class values from annotations"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct Option {
  bool value;
};
struct C {
  [[=Option{true}]] int a;
  [[=Option{false}]] int b;
};
static_assert(extract<Option>(annotations_of(^^C::a)[0]).value);
static_assert(!extract<Option>(annotations_of(^^C::b)[0]).value);
int main() { return 42; }
