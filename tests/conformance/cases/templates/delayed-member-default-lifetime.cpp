/* cf-test
purpose = "Observe the work performed by a defaulted constructor and destructor."
clauses = ["class.base.init"]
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
  ~Box() = default;
};
struct T {
  static constexpr int start = 4, end = 2;
};
int main() {
  {
    Box b;
  }
  return trace;
}
