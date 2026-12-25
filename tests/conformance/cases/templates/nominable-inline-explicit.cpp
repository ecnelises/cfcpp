/* cf-test
purpose = "An explicit instantiation in an enclosing namespace can name a template from its inline namespace."
clauses = ["temp.deduct.decl", "dcl.meaning", "namespace.def", "temp.explicit"]
mode = "run"
result = 42
*/
namespace n { inline namespace v { template<class T> int f(T) { return 42; } }
template int f<int>(int); }
int main(){return n::v::f(1);}
