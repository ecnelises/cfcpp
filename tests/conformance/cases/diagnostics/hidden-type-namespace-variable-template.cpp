/* cf-test
purpose = "A variable template hides a global alias."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
namespace N {
template<class> constexpr int M = 1;
M x = 42; // cf-fail
} // namespace N
int main() { return N::x; }
