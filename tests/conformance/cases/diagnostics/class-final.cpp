/* cf-test
purpose = "A class with the class-virt-specifier final cannot serve as a base."
clauses = ["class.derived"]
mode = "diagnose"
code = "E.class.final"
*/
struct Closed final {};
struct Derived : Closed {}; // cf-fail
