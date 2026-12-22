/* cf-test
purpose = "The sizes of a function parameter pack and its deduced type pack agree."
clauses = ["expr.sizeof","temp.variadic"]
mode = "constexpr"
*/
template<class... Ts> constexpr bool count(Ts... values) {
    return sizeof...(Ts) == sizeof...(values) && sizeof...(values) == 3;
}
static_assert(count(1, 2.0, true));
