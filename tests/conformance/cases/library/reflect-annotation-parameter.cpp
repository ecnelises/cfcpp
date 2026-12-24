/* cf-test
purpose = "Distinguish parameter annotations from annotations on its variable"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
void f([[=1]] int x);
void f([[=2]] int y) {
  constexpr auto rp = parameters_of(^^f)[0];
  constexpr auto ry = variable_of(rp);
  static_assert(ry == ^^y);
  static_assert(annotations_of(rp).size() == 2);
  static_assert(annotations_of(ry).size() == 1);
  static_assert(annotations_of(rp)[1] == annotations_of(ry)[0]);
}
int main() { return 42; }
