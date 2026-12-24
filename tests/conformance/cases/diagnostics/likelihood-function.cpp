/* cf-test
purpose = "Reject a branch hint on a function declaration"
clauses = ["dcl.attr.likelihood"]
mode = "diagnose"
code = "E.attribute.likelihood"
*/
[[likely]] void f(); // cf-fail
