/* cf-test
purpose = "A member name may not occur twice in a designated initializer list."
clauses = ["dcl.init.aggr"]
mode = "diagnose"
code = "E.init.designator"
*/
struct Item { int x; };
Item bad{.x = 1, .x = 2}; // cf-fail
