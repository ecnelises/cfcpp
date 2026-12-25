/* cf-test
purpose = "Round-trip static data members and nested type aliases with access specifiers through semantic module interfaces."
clauses = ["module.interface", "class.static.data", "dcl.typedef"]
mode = "run"
result = 42
units = ["units/semantic_class_members.cppm"]
*/
#include <type_traits>
import semantic_class_members;

static_assert(std::is_same_v<Box::Value, int>);
static_assert(std::is_same_v<Box::Self, Box>);
static_assert(Box::bias == 5);
static_assert(Box::fixed == 4);

struct SubBox : Box {
  static constexpr int get_prot() { return prot_val; }
};
static_assert(SubBox::get_prot() == 9);

int main() {
  if (Box::count != 21)
    return 1;
  Box::count += 1;
  if (Box::count != 22)
    return 2;
  if (Box::scale != 3)
    return 3;
  Box b{Box::bias + Box::fixed + SubBox::get_prot()};
  if (b.read_hidden() != 18)
    return 4;
  return Box::count + b.read_hidden() + Box::scale - 1;
}
