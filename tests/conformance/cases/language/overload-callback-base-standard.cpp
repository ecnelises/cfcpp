/* cf-test
purpose = "Preserve a standard conversion when the base constructor takes a pointer directly."
clauses = ["class.static.mfct", "conv.func"]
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
  Option(int, Result (*cb)(int, const int &), int, bool = false)
      : n(cb(40, 2).x) {}
};
template<class E> struct Receiver : Option {
  static Result run(int a, const int &b) { return {E::calc(a, b)}; }
  Receiver() : Option(1, run, 2) {}
};
struct Computer {
  static int calc(int a, int b) { return a + b; }
};
int main() { return Receiver<Computer>().n; }
