/* cf-test
purpose = "Respect global qualification on a friend specialization."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T);
namespace B {
class X {
  friend int ::L::f<int>(int);
  static constexpr int x = 42;
};
} // namespace B
template<class T> int f(T) { return B::X::x; }
} // namespace L
int main() { return L::f(1); }
