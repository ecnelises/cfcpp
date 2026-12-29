/* cf-test
purpose = "Instantiate class template members called from a user-provided constructor."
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
  Box() {}
  ~Box() {}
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
