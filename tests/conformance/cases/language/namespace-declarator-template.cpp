/* cf-test
purpose = "Find a fixed parameter class in an out-of-line function template."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int n;
};
template<class T> int f(X, T);
} // namespace N
template<class T> int N::f(X x, T t) { return x.n + t; }
int main() { return N::f({40}, 2); }
