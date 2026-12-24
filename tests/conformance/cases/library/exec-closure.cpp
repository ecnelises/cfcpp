/* cf-test
purpose = "Compose two user-defined adaptor closures by argument dependent lookup"
clauses = ["exec.adapt.obj"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
struct C : ex::sender_adaptor_closure<C> {
  template <ex::sender S> auto operator()(S &&s) const noexcept {
    return ex::just(42);
  }
};
auto c = C{} | C{};
auto a = ex::just() | c;
static_assert(std::same_as<decltype(a), decltype(ex::just(42))>);
int main() { return 42; }
