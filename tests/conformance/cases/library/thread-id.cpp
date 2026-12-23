/* cf-test
purpose = "Thread identifiers have a total order, stable equality, distinct text and consistent hashes."
clauses = ["thread.thread.id", "thread.thread.this"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>

#include <functional>
#include <iomanip>
#include <sstream>
static_assert(std::is_trivially_copyable_v<std::thread::id>);
int main() {
  std::thread::id empty;
  auto id = std::this_thread::get_id(), same = std::this_thread::get_id();
  if ((id <=> same) != 0 || id == empty || (id < empty) == (empty < id))
    return 1;
  if (std::hash<std::thread::id>{}(id) != std::hash<std::thread::id>{}(same))
    return 2;
  std::ostringstream a, b, c;
  a << std::hex << id;
  b << same;
  c << empty;
  return !a.str().empty() && a.str() == b.str() && b.str() != c.str() ? 42 : 3;
}
