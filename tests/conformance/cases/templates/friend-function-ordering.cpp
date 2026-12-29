/* cf-test
purpose = "Order two friend template candidates against a pointer parameter."
clauses = ["temp.friend", "temp.func.order"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T);
template<class T> int f(T *);
namespace B {
class X {
  friend int L::f<>(int *);
  static constexpr int x = 42;
};
} // namespace B
template<class T> int f(T *) { return B::X::x; }
} // namespace L
int main() {
  int i = 2;
  return L::f(&i);
}
