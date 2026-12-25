/* cf-test
purpose = "Substitute reference collapsing and pointer cv qualification without losing array identity"
clauses = ["temp.alias", "dcl.ref", "dcl.ptr"]
mode = "constexpr"
*/
template<class T> using R = T&&;
template<class T> using L = const T&;
template<class T> using Pointer = T volatile* const;
template<class, class> constexpr bool same = false;
template<class T> constexpr bool same<T,T> = true;
static_assert(same<R<int&>, int&>);
static_assert(same<L<int&&>, int&>);
static_assert(same<Pointer<int[2]>, volatile int (*const)[2]>);
static_assert(same<R<int()>, int(&&)()>);
