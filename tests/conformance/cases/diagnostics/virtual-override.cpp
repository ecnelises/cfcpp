/* cf-test
purpose = "Changing the cv qualification prevents an override."
clauses = ["class.virtual"]
mode = "diagnose"
code = "E.virtual.override"
*/
struct B { virtual void f() const {} };
struct D : B {
    void f() override {} // cf-fail
};
