/* cf-test
purpose = "A function declaration stops lookup before enclosing aliases."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
namespace N {
int M();
M a; // cf-fail
} // namespace N
int main() { return sizeof(N::a) ? 42 : 1; }
