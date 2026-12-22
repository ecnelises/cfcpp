/* cf-test
purpose = "A constrained hidden friend uses the class alias in both its requires-clause and exception specification."
clauses = ["basic.lookup.argdep","temp.friend","temp.constr.decl","except.spec"]
mode = "run"
result = 42
*/
template<class T>
inline constexpr bool enabled = sizeof(T)==sizeof(int);
template<class T> struct Item {
    using Key = T;
    int value;
    friend int read(Item a) noexcept(enabled<Key>) requires(enabled<Key>) {
        return a.value;
    }
};
template<class T> concept CanRead = requires(T x) { read(x); };
static_assert(CanRead<Item<int>>);
static_assert(!CanRead<Item<char>>);
static_assert(noexcept(read(Item<int>{42})));
int main(){return read(Item<int>{42});}
