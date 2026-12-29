/* cf-test
purpose = "Check a required base class operation before emission."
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
struct Box : Handle<T> {
  Box() = default;
};
int main() {
  {
    Box b;
  }
  return trace;
}
