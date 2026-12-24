/* cf-test
purpose = "Forward a custom environment to the spawned sender"
clauses = ["exec.spawn.future", "exec.write.env"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <tuple>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct Q : std::forwarding_query_t {
  template <class E> int operator()(const E &e) const noexcept {
    return e.query(*this);
  }
};
int main() {
  simple_counting_scope s;
  auto f = spawn_future(read_env(Q{}), s.get_token(), prop{Q{}, 42});
  auto r = sync_wait(std::move(f));
  sync_wait(s.join());
  return std::get<0>(*r);
}
