/* cf-test
purpose = "Check a construction requirement without generating the body."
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
static_assert(requires { B{}; });
int main() { return trace ? 1 : 42; }
