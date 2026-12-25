/* cf-test
purpose = "The direct argument still contributes its template type even if its base is itself a specialization."
clauses = ["basic.lookup.argdep", "temp.inst"]
mode = "run"
result = 42
*/
namespace a { struct A {}; template<class T> int pick(T){ return 42; } }
template<class X> struct Base {};
template<class T> struct D:Base<int> {};
int main(){ D<a::A> d; return pick(d); }
