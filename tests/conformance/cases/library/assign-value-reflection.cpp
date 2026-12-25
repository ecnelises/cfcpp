/* cf-test
purpose = "A user-declared value-parameter assignment is a copy assignment and suppresses implicit move operations."
clauses = ["meta.reflection.member.queries", "class.copy.assign"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct Cell {
  Cell& operator=(Cell);
};
consteval bool check() {
  int count = 0;
  for (auto f : members_of(^^Cell, access_context::current())) {
    if (is_move_constructor(f) || is_move_assignment(f))
      return false;
    if (is_copy_assignment(f)) {
      if (is_defaulted(f) || type_of(parameters_of(f)[0]) != ^^Cell)
        return false;
      ++count;
    }
  }
  return count == 1;
}
static_assert(check());
int main() { return 42; }
