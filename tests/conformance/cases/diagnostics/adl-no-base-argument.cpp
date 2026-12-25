/* cf-test
purpose = "A name visible only through the template argument of a base is unavailable."
clauses = ["basic.lookup.argdep", "temp.inst"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace a { struct A {}; template<class T> int pick(T){ return 1; } }
template<class T> struct Base {};
struct D : Base<a::A> {};
int main(){ D d; return pick(d); } // cf-fail
