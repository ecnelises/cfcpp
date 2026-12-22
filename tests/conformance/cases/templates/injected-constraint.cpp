/* cf-test
purpose = "An injected name in a constructor constraint denotes the current specialization."
clauses = ["temp.local","temp.constr.decl","temp.deduct"]
mode = "constexpr"
*/
template<class T, class U> constexpr bool same = false;
template<class T> constexpr bool same<T,T> = true;
template<class T> struct Item {
    T n;
    template<class U> requires (!same<U, Item>)
    constexpr Item(U v) : n(v) {}
};
constexpr Item<int> record(42);
static_assert(record.n == 42);
