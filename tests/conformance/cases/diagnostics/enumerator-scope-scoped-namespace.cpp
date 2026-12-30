/* cf-test
purpose = "Reject an enum class member through its enclosing namespace alone."
clauses = ["dcl.enum", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace N {
enum class E : int { A = 40, B = N::A + 2 }; // cf-fail
}
int main() { return int(N::E::B); }
