/* cf-test
purpose = "Reject invalid member results, non-ranges and a non-borrowed rvalue during substitution"
clauses = ["range.range","range.access.begin"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct X {
  int begin();
  int end();
};
static_assert(!std::ranges::range<X>);
static_assert(!std::ranges::range<void>);
static_assert(!std::ranges::range<int>);
template <class T>
concept Valid = requires { std::ranges::begin(T{}); };
struct A {
  int *begin();
};
static_assert(!Valid<A>);
int main() { return 42; }
