/* cf-test
purpose = "Match constexpr across the declaration and definition."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> constexpr int f(T x) { return x.n; }
} // namespace L
namespace B {
class X {
  template<class U> friend constexpr int L::f(U);
  int n = 42;
};
} // namespace B
int main() { return L::f(B::X{}); }
