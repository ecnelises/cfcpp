/* cf-test
purpose = "Check the first declaration when defining a qualified member outside its class"
clauses = ["dcl.attr.noreturn"]
mode = "diagnose"
code = "E.attribute.noreturn"
*/
struct S { void quit(); };
[[noreturn]] void S::quit() { throw 1; } // cf-fail
