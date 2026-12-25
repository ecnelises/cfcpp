/* cf-test
purpose = "A deleted implicit move remains a reflected declaration when calls fall back to copy."
clauses = ["class.copy.ctor", "class.copy.assign", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct Member {
  Member(const Member&) = default;
  Member(Member&&) = delete;
  Member& operator=(const Member&) = default;
  Member& operator=(Member&&) = delete;
};
struct Row { Member m; };
consteval bool check() {
  int count = 0;
  for (auto f : members_of(^^Row, access_context::current())) {
    if (is_move_constructor(f) || is_move_assignment(f)) {
      if (!is_defaulted(f) || !is_deleted(f))
        return false;
      ++count;
    }
  }
  return count == 2;
}
static_assert(check());
int main() { return 42; }
