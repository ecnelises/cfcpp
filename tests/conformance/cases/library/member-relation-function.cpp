/* cf-test
purpose = "A member function pointer cannot designate a corresponding data member."
clauses = ["meta.member"]
mode = "run"
result = 42
*/
#include <type_traits>

struct A {
  int x;
  int get() const { return x; }
};
int main() {
  return (!std::is_pointer_interconvertible_with_class(&A::get) &&
          !std::is_corresponding_member(&A::get, &A::get))
             ? 42
             : 1;
}
