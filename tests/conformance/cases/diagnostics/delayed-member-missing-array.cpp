/* cf-test
purpose = "Check the operations of array elements."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.lookup.name"
*/
int trace;
struct T;
template<class U> struct Handle {
  Handle() { trace = trace * 10 + U::start; }
  ~Handle() { trace = trace * 10 + U::end; } // cf-fail
};
struct Box {
  Handle<T> h[2];
  Box() = default;
};
int main() {
  {
    Box b;
  }
  return trace == 4422 ? 42 : 1;
}
