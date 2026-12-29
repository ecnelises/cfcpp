/* cf-test
purpose = "Resolve a member under a qualified namespace."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  template<class T> int f(T v) { return v.n; }
};
} // namespace N
class X {
  template<class T> friend int N::A::f(T);
  int n = 42;
};
int main() { return N::A{}.f(X{}); }
