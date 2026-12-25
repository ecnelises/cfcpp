/* cf-test
purpose = "An empty alignment pack disappears and nonempty value and type packs produce independent specifiers."
clauses = ["dcl.align", "temp.variadic"]
mode = "constexpr"
*/
template<int... N> struct Buffer { alignas(N...) char c; };
template<class... T> struct Slot { alignas(2) alignas(T...) char c; };
static_assert(alignof(Buffer<8, 1, 0>) == 8);
static_assert(alignof(Buffer<>) == 1);
static_assert(alignof(Slot<>) == 2);
static_assert(alignof(Slot<double, char>) == alignof(double));
