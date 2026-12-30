/* cf-test
purpose = "Combine candidates found through using-directives."
clauses = ["temp.deduct.call", "namespace.udir"]
mode = "run"
result = 42
*/
namespace N {
int f(char);
}
namespace M {
int f(int x) { return x + 1; }
} // namespace M
using namespace N;
using namespace M;
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); }
