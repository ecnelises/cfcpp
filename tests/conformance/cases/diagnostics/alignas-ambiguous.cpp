/* cf-test
purpose = "Reject two implicit conversions to distinct integral types as an alignment operand."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.operand"
*/
struct Width { constexpr operator int() const {return 8;} constexpr operator long() const {return 8;} };
constexpr Width w{};
alignas(w) char x; // cf-fail
