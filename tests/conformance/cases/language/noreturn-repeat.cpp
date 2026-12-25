/* cf-test
purpose = "N4861 restricts repetitions of noreturn within one attribute list"
clauses = ["dcl.attr.noreturn"]
mode = "accept"
[cxx20]
mode = "diagnose"
code = "E.attribute.noreturn"
*/
[[noreturn, noreturn]] void quit(); // cf-fail
