/* cf-test
purpose = "Support array-reference and array-pointer declarators in semantic templates"
clauses = ["module.interface", "dcl.array", "temp.deduct.call"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_array_ref.cppm"]
*/
#include <type_traits>
import semantic_array_ref;

static_assert(std::is_same_v<ArrRef<int, 3>, const int (&)[3]>);
static_assert(std::is_same_v<ArrPtr<int, 3>, const int (*)[3]>);

constexpr int check_consteval() {
  int a[3] = {10, 12, 20};
  int s1 = sum_arr(a);
  add_arr(a, 1);
  int s2 = sum_arr(a);
  int x = at_ptr(&a, 1);
  ArrHelper<int, 3> h{};
  int fl = h.first_plus_last(a);
  return (s1 == 42 && s2 == 45 && x == 13 && fl == 32) ? 0 : 1;
}

static_assert(check_consteval() == 0);

int main() {
  int a[3] = {10, 12, 20};
  int s1 = sum_arr(a);
  add_arr(a, 1);
  int s2 = sum_arr(a);
  int x = at_ptr(&a, 1);
  ArrHelper<int, 3> h{};
  int fl = h.first_plus_last(a);
  return (s1 == 42 && s2 == 45 && x == 13 && fl == 32) ? 0 : 1;
}
