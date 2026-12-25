/* cf-test
purpose = "An unqualified explicit specialization can name a template in an inline namespace."
clauses = ["temp.deduct.decl", "dcl.meaning", "namespace.def", "temp.expl.spec"]
mode = "run"
result = 42
*/
inline namespace v { template<class T> int f(T) { return 1; } }
template<> int f<int>(int) { return 42; }
int main(){return v::f(1);}
