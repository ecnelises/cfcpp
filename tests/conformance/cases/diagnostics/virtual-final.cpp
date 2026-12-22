/* cf-test
purpose = "A virtual function declared final cannot have another overrider."
clauses = ["class.virtual"]
mode = "diagnose"
code = "E.virtual.final"
*/
struct B { virtual void f() final {} };
struct D : B {
    void f() {} // cf-fail
};
