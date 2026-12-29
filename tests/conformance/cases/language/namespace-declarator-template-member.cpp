/* cf-test
purpose = "Find both a fixed namespace type and a class template parameter."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int n;
};
template<class T> struct C {
  int f(X, T);
};
} // namespace N
template<class T> int N::C<T>::f(X x, T n) { return x.n + n; }
int main() { return N::C<int>{}.f({40}, 2); }
