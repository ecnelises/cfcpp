/* cf-test
purpose = "Invoke a data member pointer and preserve the result reference"
clauses = ["exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct X {
  int n;
};
using S = decltype(just(X{42}) | then(&X::n));
static_assert(std::same_as<completion_signatures_of_t<S>,
                           completion_signatures<set_value_t(int &&)>>);
int main() { return std::get<0>(*sync_wait(just(X{42}) | then(&X::n))); }
