/* cf-test
purpose = "Check nontrivial default construction without an evaluated call."
clauses = ["temp.inst", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
int trace;
struct T;
template<class U> struct Handle {
  Handle() { trace = trace * 10 + U::start; }
  ~Handle() { trace = trace * 10 + U::end; }
};
struct B {
  Handle<T> h;
  B() = default;
};
static_assert(!std::is_trivially_default_constructible_v<B>);
int main() { return trace ? 1 : 42; }
