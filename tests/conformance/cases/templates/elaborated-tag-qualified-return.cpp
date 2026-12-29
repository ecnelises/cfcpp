/* cf-test
purpose = "Look up a previously declared qualified result type."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
namespace N {
struct S {
  int n;
};
} // namespace N
template<class T> struct N::S f(T v) { return {v}; }
int main() { return f(42).n; }
