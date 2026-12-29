/* cf-test
purpose = "An explicit template-id selects the specialization."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T);
int f(int);
namespace B {
class X {
  friend int L::f<int>(int);
  static constexpr int x = 42;
};
} // namespace B
template<class T> int f(T) { return B::X::x; }
int f(int) { return 1; }
} // namespace L
int main() { return L::f<>(1); }
