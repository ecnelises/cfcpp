/* cf-test
purpose = "A free parameter cannot force the final pack slot to be a const reference"
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
template<class T, class... U> struct Select;
template<class T, class... U> struct Select<T, const U&...> { static constexpr int n = 1; };
template<class T, class U> struct Select<T, const U&> { static constexpr int n = 2; };
static_assert(Select<int, const int&>::n == 2);
static_assert(Select<int, const int&, const long&>::n == 1);
