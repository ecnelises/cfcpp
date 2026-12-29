/* cf-test
purpose = "A global qualifier bypasses the inner namespace."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace A {
template<class U> int f(U x) { return x.n; }
} // namespace A
namespace B {
namespace A {
template<class U> int f(U x) { return x.n; }
} // namespace A
class X {
  template<class U> friend int ::A::f(U);
  int n = 42;
};
} // namespace B
int main() { return A::f(B::X{}); }
