/* cf-test
purpose = "Null data member pointers do not participate in a member relationship."
clauses = ["meta.member"]
mode = "run"
result = 42
*/
#include <type_traits>

struct B {
  int n;
};
int B::*p = nullptr;
int main() {
  return (!std::is_pointer_interconvertible_with_class(p) &&
          !std::is_corresponding_member(p, &B::n))
             ? 42
             : 1;
}
