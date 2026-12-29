/* cf-test
purpose = "Keep another implicitly deduced specialization outside the friend set."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
namespace L {
template<class T> int f(T);
namespace B {
class X {
  friend int L::f(int);
  static constexpr int x = 42;
};
} // namespace B
template<class T> int f(T) {
  return B::X::x; // cf-fail
}
} // namespace L
int main() { return L::f('a'); }
