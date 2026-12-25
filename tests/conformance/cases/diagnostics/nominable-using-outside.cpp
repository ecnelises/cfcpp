/* cf-test
purpose = "A using-declaration cannot move the target of an unqualified explicit specialization to a different namespace."
clauses = ["temp.deduct.decl", "dcl.meaning", "namespace.def", "temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
namespace n { template<class T> int f(T){return 1;} }
using n::f;
template<> int f<int>(int){ return 42; } // cf-fail
int main(){return n::f(1);}
