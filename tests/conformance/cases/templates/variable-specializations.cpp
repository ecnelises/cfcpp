/* cf-test
purpose = "A variable template selects its primary, partial and explicit specializations from the same argument list."
clauses = ["temp.class.spec.match","temp.expl.spec"]
mode = "constexpr"
[cxx23]
clauses = ["temp.spec.partial.match","temp.expl.spec"]
[cxx26]
clauses = ["temp.spec.partial.match","temp.expl.spec"]
*/
template<class T> constexpr int query = 1;
template<class T> constexpr int query<T*> = 2;
template<> constexpr int query<char*> = 3;
template<class T> struct Wrapper {};
template<class T> constexpr int query<Wrapper<T>> = 4;
static_assert(query<int> == 1);
static_assert(query<int*> == 2);
static_assert(query<char*> == 3);
static_assert(query<Wrapper<int>> == 4);
