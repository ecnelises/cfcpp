/* cf-test
purpose = "The same reflected constructor can be both explicitly defaulted and user-provided."
clauses = ["dcl.fct.def.default", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct Late { Late(); };
Late::Late() = default;
struct First { First() = default; };
consteval bool check(info type, bool provided) {
  for (auto member : members_of(type, access_context::current()))
    if (is_default_constructor(member))
      return is_defaulted(member) && is_user_provided(member) == provided;
  return false;
}
static_assert(check(^^First, false));
static_assert(check(^^Late, true));
int main() { return 42; }
