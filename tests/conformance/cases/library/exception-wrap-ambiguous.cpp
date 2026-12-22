/* cf-test
purpose = "rethrow_if_nested ignores two nested_exception subobjects."
clauses = ["except.nested"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
struct A : std::nested_exception {};
struct B : std::nested_exception {};
struct Both : A, B {};
int main() {
  Both t;
  std::rethrow_if_nested(t);
  return 42;
}
