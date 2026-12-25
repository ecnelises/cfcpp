/* cf-test
purpose = "Static functions use the access of the inherited using-declaration."
clauses = ["namespace.udecl", "class.access.spec", "class.access.base"]
mode = "run"
result = 42
*/
struct Base { protected: static int f(){return 42;} };
struct M: private Base { public: using Base::f; };
struct D: M {};
int main(){ D d; return d.f(); }
