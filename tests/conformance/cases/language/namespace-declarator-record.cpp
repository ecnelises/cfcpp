/* cf-test
purpose = "Find a parameter class after a qualified function name."
clauses = ["basic.scope.namespace", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int x;
};
int f(X);
} // namespace N
int N::f(X v) { return v.x; }
int main() { return N::f({42}); }
