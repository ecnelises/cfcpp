/* cf-test
purpose = "A public using-declaration for a protected field permits an external access through a derived object."
clauses = ["namespace.udecl", "class.access.spec", "class.access.base"]
mode = "run"
result = 42
*/
struct Base { protected: int n = 42; };
struct M: private Base { public: using Base::n; };
struct D: M {};
int main(){ D d; return d.n; }
