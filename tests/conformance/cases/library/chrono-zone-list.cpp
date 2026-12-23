/* cf-test
purpose = "Keep references and iterators stable when the remote version agrees."
clauses = ["time.zone.db.list", "time.zone.db.remote", "time.zone.db.access"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

static_assert(!std::is_copy_constructible_v<tzdb_list>);
static_assert(std::forward_iterator<tzdb_list::const_iterator>);
static_assert(
    std::is_same_v<std::iter_value_t<tzdb_list::const_iterator>, tzdb>);
int main() {
  const auto &list = get_tzdb_list();
  auto it = list.cbegin();
  auto p = &*it;
  if (p != &list.front() || p != &get_tzdb())
    return 1;
  if (remote_version() != p->version || &reload_tzdb() != p)
    return 2;
  if (it != list.begin() || it->version != p->version)
    return 3;
  return ++it == list.cend() ? 42 : 4;
}
