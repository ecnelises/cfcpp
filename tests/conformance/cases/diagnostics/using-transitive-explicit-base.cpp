/* cf-test
purpose = "A using-declaration does not make the original base conversion accessible to an explicitly qualified call."
clauses = ["namespace.udecl", "class.access.spec", "class.access.base"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct Base { int f() { return 42; } };
struct M: private Base { public: using Base::f; };
struct D: M {};
int main(){ D d; return d.Base::f(); } // cf-fail
