/* cf-test
purpose = "Look up the parameter of an out-of-line constructor."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int x;
};
struct C {
  int n;
  C(X);
};
} // namespace N
N::C::C(X x) : n(x.x) {}
int main() { return N::C(N::X{42}).n; }
