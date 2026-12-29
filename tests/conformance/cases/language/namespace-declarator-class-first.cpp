/* cf-test
purpose = "Prefer a class alias to its enclosing namespace alias."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace N {
using X = int;
struct C {
  using X = long;
  int f(X);
};
} // namespace N
int N::C::f(X v) { return int(v); }
int main() { return N::C{}.f(42L); }
