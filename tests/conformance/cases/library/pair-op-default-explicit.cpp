/* cf-test
purpose = "A pair with an explicit element default constructor is not implicitly default constructible"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
struct X {
  explicit X() = default;
};
template <class T> void take(T);
template <class T>
concept Implicit = requires { take<T>({}); };
static_assert(!Implicit<std::pair<X, int>>);
int main() { return 42; }
