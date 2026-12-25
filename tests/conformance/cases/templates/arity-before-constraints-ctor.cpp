/* cf-test
purpose = "A two-argument constructor cannot affect the one-argument move constructibility predicate."
clauses = ["over.match.viable", "temp.deduct", "temp.constr.constr"]
mode = "run"
result = 42
hosted = true
*/
#include <concepts>
struct X {
  X() = default;
  template<class T> requires std::move_constructible<T>
  explicit X(T, int);
};
static_assert(std::move_constructible<X>);
int main() { return 42; }
