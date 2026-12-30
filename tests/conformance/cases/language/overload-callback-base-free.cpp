/* cf-test
purpose = "Select a namespace overload during base construction."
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
int fn(char);
Result fn(int a, const int &b) { return {a + b}; }
struct Option {
  int n;
  Option(int, Callback cb, int, bool = false) : n(cb.v) {}
};
template<class E> struct Receiver : Option {
  static Result run(int a, const int &b) { return {E::calc(a, b)}; }
  Receiver() : Option(1, fn, 2) {}
};
struct Computer {
  static int calc(int a, int b) { return a + b; }
};
int main() { return Receiver<Computer>().n; }
