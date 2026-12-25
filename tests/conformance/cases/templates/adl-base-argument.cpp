/* cf-test
purpose = "A base specialization's template argument does not add a namespace to the associated set."
clauses = ["basic.lookup.argdep", "temp.inst"]
mode = "run"
result = 42
*/
namespace a { struct A {}; template<class T> int pick(T){ return 1; } }
template<class T> struct Base {};
struct D : Base<a::A> {};
int pick(...){ return 42; }
int main(){ D d; return pick(d); }
