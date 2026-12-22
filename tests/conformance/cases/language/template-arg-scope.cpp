/* cf-test
purpose = "An earlier binding cannot shadow an explicit type argument written at the point of instantiation."
clauses = ["temp.arg.type","temp.param"]
mode = "constexpr"
*/
struct A { int data; };
template<class A, class B = A> constexpr bool same_size = sizeof(A) == sizeof(B);
static_assert(same_size<char> && !same_size<char, A>);
