/* cf-test
purpose = "Reject dynamic initialization of the hidden object in a constinit binding."
clauses = ["dcl.pre", "dcl.struct.bind", "dcl.constinit"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
struct Item { int n; };
Item make() { return {42}; }
constinit auto [n] = make(); // cf-fail
