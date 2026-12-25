/* cf-test
purpose = "The implicit copy constructor and assignment expose a non-const reference required by an array member."
clauses = ["class.copy.ctor", "class.copy.assign", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct Member {
  Member(Member&) = default;
  Member& operator=(Member&) = default;
};
struct Row { Member cell[2]; };
consteval bool check() {
  int count = 0;
  for (auto f : members_of(^^Row, access_context::current())) {
    if (is_copy_constructor(f) || is_copy_assignment(f)) {
      if (!is_defaulted(f) || is_deleted(f) || type_of(parameters_of(f)[0]) != ^^Row&)
        return false;
      ++count;
    }
  }
  return count == 2;
}
static_assert(check());
int main() { return 42; }
