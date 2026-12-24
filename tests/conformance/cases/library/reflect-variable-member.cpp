/* cf-test
purpose = "Reflect a static data member template specialization"
clauses = ["meta.reflection.queries", "temp.static"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
namespace NS {
struct X {};
} // namespace NS
struct A {
  template <class T> static constexpr int value = 42;
};
using namespace std::meta;
static_assert(is_static_member(^^A::value<NS::X>));
static_assert(parent_of(^^A::value<NS::X>) == ^^A);
int main() { return [:^^A::value<NS::X>:]; }
