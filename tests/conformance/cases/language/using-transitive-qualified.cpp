/* cf-test
purpose = "A qualifier can select a protected using-declaration in an intermediate base even through an alias."
clauses = ["namespace.udecl", "class.access.spec", "class.access.base"]
mode = "run"
result = 42
*/
struct Base { int get() {return 42;} };
struct M: private Base { protected: using Base::get; };
struct Adaptor:M { int get(){return 0;} };
struct D: Adaptor { using A=Adaptor; int go(){return this->A::M::get();} };
int main(){return D{}.go();}
