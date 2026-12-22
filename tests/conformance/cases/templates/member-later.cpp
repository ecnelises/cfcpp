/* cf-test
purpose = "Instantiating an earlier inline definition makes a later member available in a complete-class context."
clauses = ["temp.inst"]
mode = "constexpr"
*/
template<class T> struct Wrap {
    constexpr T answer() const { return twice(21); }
    constexpr T twice(T x) const { return x + x; }
};
static_assert(Wrap<int>{}.answer() == 42);
