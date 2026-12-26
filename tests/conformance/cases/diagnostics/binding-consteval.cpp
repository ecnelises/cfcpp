/* cf-test
purpose = "A structured binding cannot be declared consteval."
clauses = ["dcl.pre", "dcl.struct.bind"]
mode = "diagnose"
code = "E.binding.specifier"
*/
struct Item { int n; };
consteval auto [n] = Item{42}; // cf-fail
