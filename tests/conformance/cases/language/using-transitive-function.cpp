/* cf-test
purpose = "A public using-declaration remains accessible through another derived class with a privately inherited original member."
clauses = ["namespace.udecl", "class.access.spec", "class.access.base"]
mode = "run"
result = 42
*/
struct Base { int f() { return 42; } };
struct M: private Base { public: using Base::f; };
struct D: M {};
int main(){ D d; return d.f(); }
