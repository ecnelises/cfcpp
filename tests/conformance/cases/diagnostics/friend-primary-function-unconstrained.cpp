/* cf-test
purpose = "Distinguish an unconstrained overload from a constrained friend."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T>
concept C = sizeof(T) == 4;
class X {
  template<C T> friend int f(T);
  static constexpr int n = 42;
};
template<class T> int f(T) {
  return X::n; // cf-fail
}
int main() { return f(2); }
