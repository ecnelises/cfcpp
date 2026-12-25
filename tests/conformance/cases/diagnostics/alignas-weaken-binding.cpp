/* cf-test
purpose = "An alignment-specifier cannot weaken the alignment of a structured binding's hidden object."
clauses = ["dcl.align", "dcl.struct.bind"]
mode = "diagnose"
code = "E.sema"
*/
struct A { double x; };
void f() {
    alignas(2) auto [x] = A{}; // cf-fail
}
