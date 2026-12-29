/* cf-test
purpose = "Observe the number and order of the element operations on a member array."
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
  Handle<T> h[2];
  Box() = default;
};
struct T {
  static constexpr int start = 4, end = 2;
};
int main() {
  {
    Box b;
  }
  return trace == 4422 ? 42 : 1;
}
