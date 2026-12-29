/* cf-test
purpose = "Use a temporary in an unevaluated call argument."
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
void f(const B &);
using R = decltype(f(B{}));
int main() { return trace ? 1 : 42; }
