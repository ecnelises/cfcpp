/* cf-test
purpose = "Request the subobject operations through two defaulted constructors."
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
  struct Inner {
    Handle<T> h;
    Inner() = default;
  };
  Inner i;
  Box() = default;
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
