/* cf-test
purpose = "The two argument orders of same_as mutually subsume each other"
clauses = ["concept.same","temp.constr.order"]
mode = "run"
result = 42
*/
#include <concepts>
template <class T, class U>
  requires std::same_as<T, U>
int f(T, U) {
  return 1;
}
template <class T, class U>
  requires std::same_as<U, T> && true
int f(T, U) {
  return 42;
}
int main() { return f(1, 2); }
