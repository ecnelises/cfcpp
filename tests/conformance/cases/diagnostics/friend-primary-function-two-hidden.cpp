/* cf-test
purpose = "Two friend declarations do not make the name ordinarily visible."
clauses = ["basic.lookup.argdep"]
mode = "diagnose"
code = "E.lookup.name"
*/
class X {
  template<class T> friend int f(T);
  static constexpr int v = 42;
};
struct Y {
  template<class U> friend int f(U) { return X::v; }
};
int main() {
  return f(1); // cf-fail
}
