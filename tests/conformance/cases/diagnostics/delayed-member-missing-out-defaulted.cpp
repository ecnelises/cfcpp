/* cf-test
purpose = "Check late defaulting when the argument remains incomplete."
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
  Box();
  ~Box();
};
Box::Box() = default;
Box::~Box() = default;
int main() {
  {
    Box b;
  }
  return trace;
}
