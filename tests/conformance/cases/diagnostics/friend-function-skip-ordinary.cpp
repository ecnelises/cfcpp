/* cf-test
purpose = "An empty template argument list excludes the ordinary function."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
namespace L {
template<class T> int f(T);
int f(int);
namespace B {
class X {
  friend int L::f<>(int);
  static constexpr int x = 42;
};
} // namespace B
template<class T> int f(T) { return 1; }
int f(int) {
  return B::X::x; // cf-fail
}
} // namespace L
int main() { return L::f(1); }
