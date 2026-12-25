/* cf-test
purpose = "An actual argument's class template specialization contributes its type argument."
clauses = ["basic.lookup.argdep", "temp.inst"]
mode = "run"
result = 42
*/
namespace a { struct A {}; template<class T> int pick(T){ return 42; } }
template<class T> struct Base {};
int main(){ Base<a::A> b;return pick(b); }
