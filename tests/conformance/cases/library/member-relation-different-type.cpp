/* cf-test
purpose = "A matching empty prefix does not admit later members of different types."
clauses = ["meta.member"]
mode = "run"
result = 42
*/
#include <type_traits>

struct Empty {};
struct A {
  [[no_unique_address]] Empty tag;
  int n;
};
struct B {
  [[no_unique_address]] Empty tag;
  long v;
};
int main() { return (!std::is_corresponding_member(&A::n, &B::v)) ? 42 : 1; }
