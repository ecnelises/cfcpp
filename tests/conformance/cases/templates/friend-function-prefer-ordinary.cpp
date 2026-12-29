/* cf-test
purpose = "Prefer a corresponding ordinary function when there is no template-id."
clauses = ["temp.friend"]
mode = "run"
result = 42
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
template<class T> int f(T) { return 1; }
int f(int) { return B::X::x; }
} // namespace L
int main() { return L::f(1); }
