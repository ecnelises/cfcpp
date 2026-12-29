/* cf-test
purpose = "A different specialization cannot use the private member."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
namespace L {
template<class T> int f(T);
namespace B {
class X {
  friend int L::f<int>(int);
  static constexpr int x = 42;
};
} // namespace B
template<class T> int f(T) {
  return B::X::x; // cf-fail
}
} // namespace L
int main() { return L::f('a'); }
