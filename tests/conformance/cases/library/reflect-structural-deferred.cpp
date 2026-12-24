/* cf-test
purpose = "Instantiate specializations before testing for structural members"
clauses = ["meta.reflection.traits", "meta.unary.prop", "temp.param", "basic.types.general"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> struct Item {
  T field;
};
static_assert(std::is_structural_v<Item<int>>);
static_assert(!std::is_structural_v<Item<volatile int>>);
static_assert(std::is_structural_v<Item<int[2]>>);
static_assert(std::is_structural_v<Item<int &>>);
static_assert(!std::is_structural_v<Item<int &&>>);
int main() { return 42; }
