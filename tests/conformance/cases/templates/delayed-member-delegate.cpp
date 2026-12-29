/* cf-test
purpose = "Keep a delegated constructor and its target in order."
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
  Box() = default;
  Box(int) : Box() {}
};
struct T {
  static constexpr int start = 4, end = 2;
};
int main() {
  {
    Box b(1);
  }
  return trace;
}
