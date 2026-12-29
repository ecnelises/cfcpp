/* cf-test
purpose = "Use an enclosing namespace class as the member parameter type."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int x;
};
struct C {
  int f(X);
};
} // namespace N
int N::C::f(X v) { return v.x; }
int main() { return N::C{}.f({42}); }
