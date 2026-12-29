/* cf-test
purpose = "Find the original function declaration in an inline namespace."
clauses = ["dcl.meaning"]
mode = "run"
result = 42
*/
namespace N {
inline namespace v1 {
struct X {
  int x;
};
int f(X);
} // namespace v1
} // namespace N
int N::f(X v) { return v.x; }
int main() { return N::f({42}); }
