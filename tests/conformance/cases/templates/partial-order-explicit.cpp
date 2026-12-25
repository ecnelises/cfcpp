/* cf-test
purpose = "A full specialization overrides both partial patterns"
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
template<class...> struct Select;
template<class T> struct Select<T> { static constexpr int n = 1; };
template<class T, class... R> struct Select<T, R...> { static constexpr int n = 2; };
template<> struct Select<int> { static constexpr int n = 42; };
static_assert(Select<int>::n == 42 && Select<char>::n == 1);
