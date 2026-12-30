/* cf-test
purpose = "Two alternatives of the first anonymous union are both pointer-interconvertible with the enclosing object."
clauses = ["meta.member", "class.union.anon"]
mode = "run"
result = 42
*/
#include <type_traits>
struct A {
  union {
    int n;
    float k;
  };
  int m;
};
int main() {
  return (std::is_pointer_interconvertible_with_class(&A::k) &&
          std::is_pointer_interconvertible_with_class(&A::n) &&
          !std::is_pointer_interconvertible_with_class(&A::m))
             ? 42
             : 1;
}
