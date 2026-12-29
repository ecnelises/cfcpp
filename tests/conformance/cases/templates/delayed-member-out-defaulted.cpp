/* cf-test
purpose = "Trace the operations selected by late defaulting."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
int trace;
struct T;
template<class U> struct Handle {
  Handle() { trace = trace * 10 + U::start; }
  ~Handle() { trace = trace * 10 + U::end; }
};
struct Box {
  Handle<T> h;
  Box();
  ~Box();
};
Box::Box() = default;
Box::~Box() = default;
struct T {
  static constexpr int start = 4, end = 2;
};
int main() {
  {
    Box b;
  }
  return trace;
}
