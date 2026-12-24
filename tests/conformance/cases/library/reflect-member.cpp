/* cf-test
purpose = "Recover the type and parent of a data member"
clauses = ["meta.reflection.queries", "meta.reflection.scope"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
  int a;
};
static_assert(is_nonstatic_data_member(^^X::a) && is_class_member(^^X::a));
static_assert(type_of(^^X::a) == ^^int);
static_assert(parent_of(^^X::a) == ^^X);
int main() { return 42; }
