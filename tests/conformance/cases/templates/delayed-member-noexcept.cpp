/* cf-test
purpose = "Query an exception specification without evaluating the constructor."
clauses = ["temp.inst", "except.spec"]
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
static_assert(noexcept(B{}) == false);
int main() { return trace ? 1 : 42; }
