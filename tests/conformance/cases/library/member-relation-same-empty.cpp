/* cf-test
purpose = "A runtime pointer to one of two empty members of the same type must distinguish them."
clauses = ["meta.member"]
mode = "run"
result = 42
*/
#include <type_traits>
struct E {};
struct A {
  [[no_unique_address]] E first;
  [[no_unique_address]] E next;
};
bool test(E A::*p) { return std::is_pointer_interconvertible_with_class(p); }
int main() {
  return (test(&A::first) && !test(&A::next) && !test(nullptr)) ? 42 : 1;
}
