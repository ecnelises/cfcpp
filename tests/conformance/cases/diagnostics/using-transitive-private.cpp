/* cf-test
purpose = "Private access on an intermediate using-declaration remains in force in a further derived class."
clauses = ["namespace.udecl", "class.access.spec", "class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct Base { int f(){return 42;} };
struct M: Base { private: using Base::f; };
struct D: M {};
int main(){ D d; return d.f(); } // cf-fail
