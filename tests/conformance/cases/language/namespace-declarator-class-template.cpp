/* cf-test
purpose = "Look up a class template in a dependent function parameter."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct X {
  T n;
};
template<class T> int f(X<T>);
} // namespace N
template<class T> int N::f(X<T> x) { return x.n; }
int main() { return N::f(N::X<int>{42}); }
