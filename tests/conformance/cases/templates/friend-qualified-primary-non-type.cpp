/* cf-test
purpose = "Match the second non-type parameter position after renaming it."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
namespace L {
template<class T, int N> int f(T t) { return t.n + N; }
} // namespace L
class X {
  template<class U, int M> friend int L::f(U);
  int n = 40;
};
int main() { return L::f<X, 2>(X{}); }
