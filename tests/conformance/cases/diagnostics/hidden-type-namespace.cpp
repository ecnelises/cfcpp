/* cf-test
purpose = "A namespace variable hides an alias from an enclosing namespace."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
namespace N {
int M;
using A = M; // cf-fail
} // namespace N
int main() { return sizeof(N::A) ? 42 : 1; }
