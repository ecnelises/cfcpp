/* cf-test
purpose = "Member decomposition cannot combine members declared in a base and in the derived class."
clauses = ["dcl.struct.bind"]
mode = "diagnose"
code = "E.binding.base"
*/
struct Base { int x; };
struct Derived : Base { int y; };
void f(Derived d) {
    auto [x,y] = d; // cf-fail
}
