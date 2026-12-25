/* cf-test
purpose = "The strictest type in a class-head alignment pack applies regardless of pack order."
clauses = ["dcl.align", "temp.variadic"]
mode = "constexpr"
*/
template<class... T> struct alignas(T...) Block { char c; };
static_assert(alignof(Block<double, char>) == alignof(double));
static_assert(alignof(Block<char, double>) == alignof(double));
static_assert(alignof(Block<>) == alignof(char));
