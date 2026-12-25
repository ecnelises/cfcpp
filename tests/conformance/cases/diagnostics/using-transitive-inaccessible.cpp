/* cf-test
purpose = "A public using-declaration in a private base still requires an accessible path to that base."
clauses = ["namespace.udecl", "class.access.spec", "class.access.base"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct Base { protected: int f(){return 42;} };
struct M: Base { public: using Base::f; };
struct D: private M {};
int main(){ D d; return d.f(); } // cf-fail
