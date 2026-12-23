/* cf-test
purpose = "Keep conversion to a value distinct from binding to an rvalue reference"
clauses = ["meta.rel","dcl.init.ref"]
mode = "run"
result = 42
hosted = true
*/
#include <type_traits>
struct Ref {
  operator int &() const;
};
static_assert(std::is_convertible_v<Ref, int>);
static_assert(std::is_convertible_v<Ref, int &>);
static_assert(!std::is_convertible_v<Ref, int &&>);
static_assert(!std::is_constructible_v<int &&, Ref>);
int main() { return 42; }
