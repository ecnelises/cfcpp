/* cf-test
purpose = "Deduce a forwarding reference against an lvalue parameter."
clauses = ["temp.friend", "temp.deduct.decl"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T &&);
namespace B {
class X {
  friend int L::f<>(int &);
  static constexpr int x = 42;
};
} // namespace B
template<class T> int f(T &&) { return B::X::x; }
} // namespace L
int main() {
  int i = 1;
  return L::f(i);
}
