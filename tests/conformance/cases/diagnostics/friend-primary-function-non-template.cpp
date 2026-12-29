/* cf-test
purpose = "Keep an ordinary function outside a template grant."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  template<class T> friend int f(T);
  static constexpr int n = 42;
};
template<class T> int f(T) { return X::n; }
int f(int) {
  return X::n; // cf-fail
}
int main() { return f(1); }
