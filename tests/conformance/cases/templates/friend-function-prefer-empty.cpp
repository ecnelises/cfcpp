/* cf-test
purpose = "An empty template-id selects the template even beside an ordinary function."
clauses = ["temp.friend"]
mode = "run"
result = 42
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
template<class T> int f(T) { return B::X::x; }
int f(int) { return 1; }
} // namespace L
int main() { return L::f<>(1); }
