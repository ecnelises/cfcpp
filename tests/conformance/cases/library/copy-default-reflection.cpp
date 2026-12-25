/* cf-test
purpose = "Reflection identifies the original copy and move constructors, retaining their extra parameters and excluding duplicate implicit members."
clauses = ["meta.reflection.member.queries", "class.copy.ctor"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct Item {
  Item(const Item&, int = 42) {}
  Item(Item&&, long = 1) {}
};
consteval bool check() {
  int copies = 0;
  int moves = 0;
  for (auto f : members_of(^^Item, access_context::current())) {
    if (is_copy_constructor(f) || is_move_constructor(f)) {
      if (is_defaulted(f) || parameters_of(f).size() != 2)
        return false;
      copies += is_copy_constructor(f);
      moves += is_move_constructor(f);
    }
  }
  return copies == 1 && moves == 1;
}
static_assert(check());
int main() { return 42; }
