/* cf-test
purpose = "Deduce a friend specialization with an empty template argument list."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T);
namespace B {
class X {
  friend int L::f<>(int);
  static constexpr int x = 42;
};
} // namespace B
template<class T> int f(T) { return B::X::x; }
} // namespace L
int main() { return L::f(1); }
