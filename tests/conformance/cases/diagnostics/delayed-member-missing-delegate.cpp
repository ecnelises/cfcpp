/* cf-test
purpose = "Require the target operation of a delegating constructor."
clauses = ["temp.point"]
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
  Box(int) : Box() {}
};
int main() {
  {
    Box b(1);
  }
  return trace;
}
