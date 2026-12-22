/* cf-test
purpose = "A dependent call can find declarations in an associated namespace at instantiation."
clauses = ["basic.lookup.argdep","temp.dep.candidate"]
mode = "run"
result = 42
*/
namespace data { struct A {}; }
template<class T> int f(T x) { return read(x); }
namespace data { int read(A){return 42;} }
int main(){ return f(data::A{}); }
