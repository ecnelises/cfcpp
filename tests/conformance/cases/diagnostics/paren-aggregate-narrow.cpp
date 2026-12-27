/* cf-test
purpose = "Braces around a parenthesized aggregate argument still disallow narrowing."
clauses = ["dcl.init", "dcl.init.aggr", "dcl.init.list"]
mode = "diagnose"
code = "E.init.narrowing"
*/
struct Row { int n; };
Row valid(1.5);
Row invalid({1.5}); // cf-fail
