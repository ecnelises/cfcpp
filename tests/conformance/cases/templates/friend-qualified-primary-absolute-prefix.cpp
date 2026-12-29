/* cf-test
purpose = "Start a multi-component qualifier at global scope."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace H::L {
template<class T> int f(T x) { return x.n; }
} // namespace H::L
namespace B {
class X {
  template<class U> friend int ::H::L::f(U);
  int n = 42;
};
} // namespace B
int main() { return H::L::f(B::X{}); }
