/* cf-test
purpose = "Deny access to the unselected pointer overload."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  template<class T> friend int f(T);
  static constexpr int n = 42;
};
template<class T> int f(T) { return X::n; }
template<class T> int f(T *) {
  return X::n; // cf-fail
}
int main() {
  int a;
  return f(&a);
}
