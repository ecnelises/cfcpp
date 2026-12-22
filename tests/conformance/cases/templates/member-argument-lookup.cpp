/* cf-test
purpose = "A type in a template argument can be formed from a non-static member of the enclosing function's implicit object."
clauses = ["basic.lookup.unqual","temp.arg.type","dcl.type.decltype"]
mode = "constexpr"
*/
template<class T> using Identity = T;
template<class... T> constexpr int count = sizeof...(T);
template<class T> struct Box {
    T n;
    constexpr T read() const {
        using U = Identity<decltype(n + 1)>;
        static_assert(count<decltype(n),decltype(this->n)> == 2);
        return U(n + 1);
    }
};
static_assert(Box<int>{41}.read() == 42);
