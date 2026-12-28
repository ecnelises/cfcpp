/* cf-test
purpose = "Substitute the result type in a nested function pointer parameter."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
int answer() { return 42; }
template <class R, template <R (*)()> class F> struct A {
  int get() { return F<answer>::read(); }
};
template <int (*P)()> struct Call {
  static int read() { return P(); }
};
int main() { return A<int, Call>{}.get(); }
