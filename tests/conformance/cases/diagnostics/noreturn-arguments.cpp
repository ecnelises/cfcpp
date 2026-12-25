/* cf-test
purpose = "A noreturn attribute cannot take arguments"
clauses = ["dcl.attr.noreturn"]
mode = "diagnose"
code = "E.attribute.noreturn"
*/
[[noreturn(42)]] void f(); // cf-fail
