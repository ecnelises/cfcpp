/* cf-test
purpose = "Inspect explicit result types without instantiating a function object body"
clauses = ["meta.rel", "meta.trans.other", "func.require"]
mode = "run"
result = 42
*/
#include <type_traits>
struct F {
  template <class T> int operator()(T) const noexcept {
    static_assert(sizeof(T) == 0);
    return 0;
  }
};
static_assert(std::is_invocable_v<F, int>);
static_assert(std::is_nothrow_invocable_v<F, int>);
static_assert(std::is_same_v<std::invoke_result_t<F, long>, int>);
int main() { return 42; }
