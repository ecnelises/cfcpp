/* cf-test
purpose = "A non-inline namespace reached by a directive cannot compete with a nominable template for an explicit instantiation."
clauses = ["basic.scope.scope", "temp.deduct.decl", "dcl.meaning", "namespace.udir"]
mode = "run"
result = 42
years = [23, 26]
*/
namespace other { template<int> int read() { return 1; } }
using namespace other;
template<int> int read() { return 42; }
template int read<0>();
int main() { return ::read<0>(); }
