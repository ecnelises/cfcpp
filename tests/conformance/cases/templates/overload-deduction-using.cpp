/* cf-test
purpose = "Combine ordinary functions introduced by two using-declarations."
clauses = ["temp.deduct.call", "namespace.udecl"]
mode = "run"
result = 42
*/
namespace N {
int f(char);
}
namespace M {
int f(int x) { return x + 1; }
} // namespace M
using M::f;
using N::f;
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); }
