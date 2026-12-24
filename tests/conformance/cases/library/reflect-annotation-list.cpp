/* cf-test
purpose = "Combine shared and declarator-specific annotations"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S {
  [[=1]] int a, b[[=2]];
};
static_assert(annotations_of(^^S::a).size() == 1);
static_assert(annotations_of(^^S::b).size() == 2);
int main() { return 42; }
