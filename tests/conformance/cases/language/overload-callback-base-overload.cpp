/* cf-test
purpose = "Select a static overload by the parameter list of a converting constructor."
clauses = ["class.static.mfct", "over.over", "class.base.init"]
mode = "run"
result = 42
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
  static Result run(int a, const int &b) { return {E::calc(a, b)}; }
  Receiver() : Option(1, run, 2) {}
};
struct Computer {
  static int calc(int a, int b) { return a + b; }
};
int main() { return Receiver<Computer>().n; }
