/* cf-test
purpose = "Reject an explicit conversion to an integer as an alignment operand."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.operand"
*/
struct Width { explicit constexpr operator int() const {return 8;} };
constexpr Width w{};
alignas(w) char x; // cf-fail
