/* cf-test
purpose = "Forming an address beyond the one-past pointer is not a constant expression"
clauses = ["temp.param","temp.arg.nontype"]
mode = "diagnose"
code = "E.constexpr"
*/
int x[2];
template <auto p> struct Tag {};
Tag<x + 3> t; // cf-fail
