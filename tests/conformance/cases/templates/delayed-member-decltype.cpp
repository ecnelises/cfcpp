/* cf-test
purpose = "Form the type of a temporary without invoking its constructor."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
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
using R = decltype(B{});
static_assert(sizeof(R) > 0);
int main() { return trace ? 1 : 42; }
