/* cf-test
purpose = "Reference compatibility cannot add noexcept to the referred function."
clauses = ["dcl.init.ref", "conv.fctptr", "except.spec"]
mode = "diagnose"
code = "E.type.reference"
*/
using Safe = int(int) noexcept;
int read(int n) { return n + 12; }
Safe &fn = read; // cf-fail
