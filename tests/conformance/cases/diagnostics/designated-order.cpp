/* cf-test
purpose = "The designators must form a subsequence of the declared member order."
clauses = ["dcl.init.aggr"]
mode = "diagnose"
code = "E.init.designator"
*/
struct Pair { int x; int y; };
Pair bad{.y = 2, .x = 1}; // cf-fail
