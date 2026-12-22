/* cf-test
purpose = "A final unnamed forwarding-reference pack and a logical fold retain distinct meanings even for an empty pack."
clauses = ["temp.variadic","expr.prim.fold"]
mode = "constexpr"
*/
template<class... T> constexpr int size(T&&...) { return sizeof...(T); }
template<class... T> constexpr bool all(T... values) {
    return (values && ...);
}
static_assert(size() == 0 && size(1,2) == 2);
static_assert(all() && all(true,true) && !all(true,false));
