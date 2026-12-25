/* cf-test
purpose = "A non-inline static constant member needs equivalent alignment on its out-of-class definition."
clauses = ["dcl.align", "class.static.data"]
mode = "diagnose"
code = "E.align.redeclaration"
*/
struct Block { alignas(8) static const int value = 42; };
const int Block::value; // cf-fail
