/* cf-test
purpose = "Constructing with an explicit argument does not require the default constructor's exception specification."
clauses = ["temp.inst","except.spec"]
mode = "run"
result = 42
hosted = false
*/
struct Arg {
  Arg() = delete;
  explicit Arg(int) {}
};
template <class T> struct A {
  A() noexcept(noexcept(T()));
  explicit A(int x) : n(x) {}
  int n;
};
int main() {
  A<Arg> a(42);
  return a.n;
}
