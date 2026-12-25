/* cf-test
purpose = "A public using-declaration does not change the access of a qualified original member."
clauses = ["namespace.udecl", "class.access.spec", "class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct Base { protected: int f(){return 42;} };
struct M: Base { public: using Base::f; };
struct D: M {};
int main(){ D d; return d.Base::f(); } // cf-fail
