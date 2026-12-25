/* cf-test
purpose = "A protected field imported across private inheritance remains accessible in a further derived class."
clauses = ["namespace.udecl", "class.access.spec", "class.access.base"]
mode = "run"
result = 42
*/
struct Base { int n = 42; };
struct M: private Base { protected: using Base::n; };
struct D: M { int f(){return n;} };
int main(){ D d; return d.f(); }
