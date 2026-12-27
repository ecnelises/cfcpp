/* cf-test
purpose = "Do not appertain multiple parenthesized arguments to the elements of an array member."
clauses = ["dcl.init", "dcl.init.aggr", "dcl.init.list"]
mode = "diagnose"
code = "E.sema"
*/
struct Record { int values[2]; int count; };
Record valid{1, 2, 3};
Record invalid(1, 2, 3); // cf-fail
