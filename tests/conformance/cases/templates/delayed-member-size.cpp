/* cf-test
purpose = "Check the containing layout when the element class is still incomplete."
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
static_assert(sizeof(B) > 0);
int main() { return trace ? 1 : 42; }
