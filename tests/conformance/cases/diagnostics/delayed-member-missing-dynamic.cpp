/* cf-test
purpose = "Require the subobject operations for a new-expression."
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
  Handle<T> h;
  Box() = default;
};
int main() {
  auto p = new Box;
  delete p;
  return trace;
}
