/* cf-test
purpose = "Use the alignment of the selected partial specialization and leave the primary template unchanged."
clauses = ["dcl.align", "temp.spec.partial"]
mode = "constexpr"
[cxx20]
clauses = ["dcl.align", "temp.class.spec"]
*/
template<class T> struct alignas(2) Block { char c; };
template<class T> struct alignas(T) Block<T*> { char c; };
static_assert(alignof(Block<double>) == 2);
static_assert(alignof(Block<double*>) == alignof(double));
