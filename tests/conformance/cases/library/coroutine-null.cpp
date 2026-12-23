/* cf-test
purpose = "Reset and convert empty handles and reimport an exported null address."
clauses = ["coroutine.handle.con","coroutine.handle.export.import"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
struct P {};
constexpr std::coroutine_handle<> e{};
constexpr std::coroutine_handle<P> p = nullptr;
static_assert(!e && !p);
static_assert(e.address() == nullptr);
static_assert(std::coroutine_handle<>::from_address(e.address()) == e);
static_assert(e == p);
int main() {
  auto h = p;
  h = nullptr;
  return !h && h == e ? 42 : 1;
}
