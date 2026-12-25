/* cf-test
purpose = "The same class can be a base and a separate argument whose template argument contributes a namespace."
clauses = ["basic.lookup.argdep", "temp.inst"]
mode = "run"
result = 42
*/
namespace a { struct A {}; template<class T, class U> int pick(T,U){ return 42; } }
template<class T> struct Base {};
struct D : Base<a::A> {};
int main(){ D d; Base<a::A> b; return pick(d,b); }
