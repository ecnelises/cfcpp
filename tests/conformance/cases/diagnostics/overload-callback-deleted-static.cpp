/* cf-test
purpose = "Reject a deleted static member selected through a callback in a base initializer."
clauses = ["class.static.mfct", "over.over", "class.base.init", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct Result {
  int x;
};
struct Callback {
  Callback(void (*)(unsigned, int &)) : v(0) {}
  Callback(Result (*p)(int, const int &)) : v(p(40, 2).x) {}
  int v;
};
struct Option {
  int n;
  Option(int, Callback cb, int, bool = false) : n(cb.v) {}
};
template<class E> struct Receiver : Option {
  static Result run(int a, int b, int c) { return {}; }
  static Result run(int a, const int &b) = delete;
  Receiver() : Option(1, run, 2) {} // cf-fail
};
struct Computer {
  static int calc(int a, int b) { return a + b; }
};
int main() { return Receiver<Computer>().n; }
