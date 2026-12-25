/* cf-test
purpose = "Explicit qualification of a public member selects its own access even when its using-declaration is private."
clauses = ["namespace.udecl", "class.access.spec", "class.access.base"]
mode = "run"
result = 42
*/
struct Base { int f(){return 42;} };
struct M: Base { private: using Base::f; };
struct D: M {};
int main(){ D d; return d.Base::f(); }
