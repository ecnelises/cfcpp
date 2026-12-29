/* cf-test
purpose = "A member function template friend does not grant every specialization access."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
struct F {
  template<class T> static int f(T);
};
class X {
  friend int F::f<int>(int);
  static constexpr int x = 42;
};
template<class T> int F::f(T) {
  return X::x; // cf-fail
}
int main() { return F::f('x'); }
