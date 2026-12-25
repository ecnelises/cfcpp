/* cf-test
purpose = "Only a template nominable in the written namespace can be explicitly specialized even if a using-declaration introduces a more specialized match."
clauses = ["temp.deduct.decl", "dcl.meaning", "namespace.udecl", "basic.scope.scope", "temp.expl.spec"]
mode = "run"
result = 42
years = [23, 26]
*/
namespace n { inline namespace v { template<class T> int f(T) { return 1; } }
namespace p {template<class T> int f(T*) {return 2;}} using p::f; }
template<> int n::f(int*) { return 42; }
int main(){int v=0;return n::v::f(&v);}
