/* cf-test
purpose = "An explicit instantiation cannot choose between equally specialized function templates in the inline namespace set."
clauses = ["temp.deduct.decl", "dcl.meaning", "namespace.def", "temp.explicit"]
mode = "diagnose"
code = "E.template.specialization"
*/
namespace n { inline namespace v { template<class T> int f(T) {return 1;} } template<class T> int f(T) {return 1;} }
template int n::f<int>(int); // cf-fail
int main(){return 42;}
