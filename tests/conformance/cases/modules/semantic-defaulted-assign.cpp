/* cf-test
purpose = "Preserve defaulted copy/move constructors and assignment operators, including ref-qualified and implicitly deleted forms, across semantic module interfaces."
clauses = ["class.copy.assign", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_defaulted_assign.cppm"]
*/
#include <type_traits>
#include <utility>
import semantic_defaulted_assign;

static_assert(std::is_copy_assignable_v<Item>);
static_assert(std::is_nothrow_move_assignable_v<Item>);
static_assert(std::is_trivially_copy_assignable_v<Item>);
static_assert(std::is_copy_assignable_v<RefQual>);
static_assert(!std::is_copy_assignable_v<ConstMember>);

constexpr int check_const() {
  Item a{};
  a.b = 10;
  a.v = 12;
  a.arr[0] = 9;
  a.arr[1] = 11;
  Item b{};
  b = a;
  Item c{};
  c = std::move(b);
  RefQual r1{};
  r1.x = 7;
  RefQual r2{};
  r2 = r1;
  return c.b + c.v + c.arr[0] + c.arr[1] + (r2.x - 7);
}
static_assert(check_const() == 42);

int main() {
  Item a{};
  a.b = 5;
  a.v = 15;
  a.arr[0] = 10;
  a.arr[1] = 12;
  Item b{};
  Item &(Item::*assign)(const Item &) = &Item::operator=;
  (b.*assign)(a);
  Item c{};
  c = std::move(b);
  if (c.b + c.v + c.arr[0] + c.arr[1] != 42)
    return 1;
  ConstMember cm(42);
  if (cm.c != 42)
    return 2;
  return check_const();
}
