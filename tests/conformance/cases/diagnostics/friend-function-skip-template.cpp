/* cf-test
purpose = "Do not grant the specialization access when an ordinary function matches."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
namespace L {
template<class T> int f(T);
int f(int);
namespace B {
class X {
  friend int L::f(int);
  static constexpr int x = 42;
};
} // namespace B
template<class T> int f(T) {
  return B::X::x; // cf-fail
}
int f(int) { return 1; }
} // namespace L
int main() { return L::f<>(1); }
