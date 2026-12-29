/* cf-test
purpose = "Test a default initialization requirement in a dependent concept."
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
template<class U>
concept Has = requires { U{}; };
static_assert(Has<B>);
int main() { return trace ? 1 : 42; }
