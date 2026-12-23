/* cf-test
purpose = "A union member is interconvertible with its object and null member pointers never correspond."
clauses = ["meta.member","class.mem"]
mode = "run"
result = 42
hosted = false
*/
#include <type_traits>
#include <cstddef>
union U {
  int x;
  int y;
};
struct S {
  int x;
};
int main() {
  int U::*u = nullptr;
  int S::*s = nullptr;
  return std::is_pointer_interconvertible_with_class(&U::y) &&
                 !std::is_pointer_interconvertible_with_class(u) &&
                 !std::is_corresponding_member(s, s) &&
                 !std::is_corresponding_member(&U::x, &U::x)
             ? 42
             : 0;
}
