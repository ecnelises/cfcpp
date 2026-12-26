/* cf-test
purpose = "Inline is excluded from the specifier sequence of a structured binding."
clauses = ["dcl.pre", "dcl.struct.bind"]
mode = "diagnose"
code = "E.binding.specifier"
*/
struct Item { int n; };
inline auto [n] = Item{42}; // cf-fail
