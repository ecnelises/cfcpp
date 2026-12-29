/* cf-test
purpose = "Use an empty namespace qualifier to select a global template."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> int f(T x) { return x.n; }
namespace B {
class X {
  template<class U> friend int ::f(U);
  int n = 42;
};
} // namespace B
int main() { return f(B::X{}); }
