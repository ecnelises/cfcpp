/* cf-test
purpose = "Neither repeated parameters nor a concrete first operand are sufficient to order these function pointers."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "diagnose"
code = "E.template.ambiguous"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
template<class> struct Trait { static constexpr int n = 0; };
template<class U, class R> struct Trait<R(*)(int,U)> { static constexpr int n = 42; };
template<class T, class R> struct Trait<R(*)(T,T)> { static constexpr int n = 1; };
static_assert(Trait<int(*)(int,int)>::n == 42); // cf-fail
