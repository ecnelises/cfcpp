/* cf-test
purpose = "Retain the reference category of a receiver environment"
clauses = ["exec.get.env"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <type_traits>

namespace ex = std::execution;
struct Receiver {
  ex::env<> environment;
  const ex::env<> &get_env() const noexcept { return environment; }
};
static_assert(std::is_same_v<ex::env_of_t<Receiver>, const ex::env<> &>);
static_assert(std::is_same_v<ex::env_of_t<int>, ex::env<>>);
int main() {
  Receiver r;
  return &ex::get_env(r) == &r.environment ? 42 : 1;
}
