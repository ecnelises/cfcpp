/* cf-test
purpose = "Allow pointer qualification and reject slicing in a constructor"
clauses = ["range.subrange.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
struct B {
  int n;
};
struct D : B {
  int m;
};
static_assert(!std::constructible_from<r::subrange<B *>, D *, B *>);
static_assert(std::constructible_from<r::subrange<const int *>, int *, int *>);
int main() { return 42; }
