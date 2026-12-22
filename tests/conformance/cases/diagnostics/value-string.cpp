/* cf-test
purpose = "A string literal cannot supply the address of a pointer template argument"
clauses = ["temp.param","temp.arg.nontype"]
mode = "diagnose"
code = "E.template.address"
*/
template <auto p> struct Tag {};
Tag<"hello"> t; // cf-fail
