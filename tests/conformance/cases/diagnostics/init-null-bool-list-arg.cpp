/* cf-test
purpose = "An argument list containing nullptr does not match a bool parameter."
clauses = ["dcl.init", "conv.bool", "over.ics.list"]
mode = "diagnose"
code = "E.overload.none"
*/
void take(bool);
void f() { take({nullptr}); } // cf-fail
