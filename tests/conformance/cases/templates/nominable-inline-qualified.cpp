/* cf-test
purpose = "A qualified specialization finds the same primary through its enclosing namespace."
clauses = ["temp.deduct.decl", "dcl.meaning", "namespace.def", "temp.expl.spec"]
mode = "run"
result = 42
*/
namespace n { inline namespace v { template<class T> int f(T) { return 1; } } }
template<> int n::f<int>(int) { return 42; }
int main(){return n::v::f(1);}
