/* cf-test
purpose = "An explicit operator call inside a template argument keeps the template list on its name"
clauses = ["temp.names", "temp.arg.nontype"]
mode = "constexpr"
*/
struct F { template<class T, class U> constexpr int operator()() const {return sizeof(T) + sizeof(U);} };
template<int N> struct V {static constexpr int value=N;};
static_assert(V<F{}.operator()<char, char>()>::value == 2);
