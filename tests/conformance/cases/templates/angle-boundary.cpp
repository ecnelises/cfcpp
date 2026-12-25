/* cf-test
purpose = "Numeric and grouped comparisons do not consume a following comma or nested template closer"
clauses = ["temp.names", "temp.arg.nontype"]
mode = "constexpr"
*/
template<bool B, class T> struct Test { static constexpr bool value = B; };
template<class T> struct Box : T {};
static_assert(Box<Test<1 < 2, int>>::value);
static_assert(!Test<(3 + 4) < 6, int>::value);
