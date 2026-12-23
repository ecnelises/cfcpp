/* cf-test
purpose = "Reject array slicing when constructing the first iterator"
clauses = ["range.subrange.ctor"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <ranges>
namespace r = std::ranges;
struct Base {
  int x;
};
struct Derived : Base {
  int y;
};
int main() {
  Derived a[2];
  Base *e = &a[1];
  r::subrange<Base *> s(a, e); // cf-fail
  return 1;
}
