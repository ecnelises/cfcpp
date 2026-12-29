/* cf-test
purpose = "Require cleanup for a user-provided constructor."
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
  Box() {}
  ~Box() {}
};
int main() {
  {
    Box b;
  }
  return trace;
}
