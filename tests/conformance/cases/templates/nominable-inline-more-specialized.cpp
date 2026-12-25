/* cf-test
purpose = "Partial ordering chooses between function templates in an enclosing namespace and its inline namespace."
clauses = ["temp.deduct.decl", "dcl.meaning", "namespace.def", "temp.expl.spec"]
mode = "run"
result = 42
*/
namespace n { inline namespace v { template<class T> int f(T){return 1;} }
template<class T> int f(T*){return 2;} }
template<> int n::f(int*){return 42;}
int main(){int v=0;return n::f(&v);}
