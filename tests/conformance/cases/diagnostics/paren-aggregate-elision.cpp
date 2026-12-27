/* cf-test
purpose = "A parenthesized initializer supplies one expression per aggregate element and cannot elide the braces of a nested class."
clauses = ["dcl.init", "dcl.init.aggr", "dcl.init.list"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct Point { int x, y; };
struct Line { Point first; int length; };
Line valid{1, 2, 3};
Line invalid(1, 2, 3); // cf-fail
