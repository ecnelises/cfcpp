/* cf-test
purpose = "A second using-declaration can change the accessibility of an already imported function."
clauses = ["namespace.udecl", "class.access.spec", "class.access.base"]
mode = "run"
result = 42
*/
struct Base { protected: int f(){return 42;} };
struct M: private Base { protected: using Base::f; };
struct D: M { public: using M::f; };
int main(){ D d; return d.f(); }
