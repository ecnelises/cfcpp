/* cf-test
purpose = "Require a movable but noncopyable buffer and preserve the typed stream observer."
clauses = ["syncstream.osyncstream.cons","syncstream.osyncstream.members"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
#include <type_traits>
static_assert(!std::is_copy_assignable_v<std::syncbuf>);
static_assert(std::is_move_constructible_v<std::osyncstream>);
static_assert(std::is_nothrow_move_constructible_v<std::osyncstream>);
int main() {
  std::ostringstream b;
  std::osyncstream s(b);
  const auto &r = s;
  return r.rdbuf()->get_wrapped() == b.rdbuf() && r.get_wrapped() == b.rdbuf()
             ? 42
             : 1;
}
