/* cf-test
purpose = "Construct a custom environment from the owned environment"
clauses = ["task.state", "task.promise"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct Q : std::forwarding_query_t {
  template <class E> auto operator()(const E &e) const noexcept {
    return e.query(*this);
  }
};
struct E {
  int n = 0;
  template <class Env> struct env_type {
    int value;
    env_type(const Env &e) : value(e.query(Q{})) {}
  };
  template <class T> E(T &other) : n(other.value) {}
  int query(Q) const noexcept { return n; }
};
task<int, E> f() { co_return co_await read_env(Q{}); }
int main() {
  auto r = sync_wait(write_env(f(), prop{Q{}, 42}));
  return std::get<0>(*r);
}
