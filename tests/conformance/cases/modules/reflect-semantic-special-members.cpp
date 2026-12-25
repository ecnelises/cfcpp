/* cf-test
purpose = "Reflect special member functions and method qualifiers on module-imported aggregates, templates, and non-aggregate structural classes."
clauses = ["meta.reflection.queries", "meta.reflection.member.queries", "module.interface"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/reflect_special_members.cppm"]
*/
import reflect_special_members;
#include <meta>
using namespace std::meta;

consteval int count_if(info r, bool (*pred)(info)) {
  int n = 0;
  for (info m : members_of(r, access_context::unchecked()))
    if (pred(m))
      ++n;
  return n;
}
consteval bool check_explicit() {
  for (info m : members_of(^^ExplicitVal, access_context::unchecked()))
    if (is_constructor(m) && is_user_provided(m))
      return is_explicit(m) && is_noexcept(m);
  return false;
}
consteval bool check_sum() {
  for (info m : members_of(^^Derived, access_context::unchecked()))
    if (has_identifier(m) && identifier_of(m) == "sum")
      return is_const(m) && is_noexcept(m) && is_user_provided(m);
  return false;
}
consteval bool has_dmi(info r) {
  for (info f : nonstatic_data_members_of(r, access_context::unchecked()))
    if (has_default_member_initializer(f))
      return true;
  return false;
}

static_assert(count_if(^^Agg, is_special_member_function) == 6);
static_assert(count_if(^^Agg, is_user_declared) == 0);
static_assert(count_if(^^Agg, is_defaulted) == 6);
static_assert(has_dmi(^^Agg));
static_assert(count_if(^^Derived, is_constructor) == 3);
static_assert(count_if(^^Derived, is_special_member_function) == 5);
static_assert(count_if(^^Box<int>, is_special_member_function) == 6);
static_assert(check_explicit());
static_assert(check_sum());

int main() { return Derived{18, 24}.sum(); }
