/* cf-test
purpose = "Resolve a friend of a class in a nested namespace in its parent."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T x) { return x.n; }
} // namespace L
namespace L::B {
class X {
  template<class U> friend int L::f(U);
  int n = 42;
};
} // namespace L::B
int main() { return L::f(L::B::X{}); }
