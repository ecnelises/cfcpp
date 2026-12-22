/* cf-test
purpose = "An aggregate deduction candidate uses the corresponding member declarations."
clauses = ["over.match.class.deduct","dcl.type.class.deduct"]
mode = "constexpr"
*/
template<class X, class Y> struct Duo { X first; Y second; };
constexpr Duo values{2, 40L};
constexpr auto copy = Duo{values};
static_assert(sizeof(copy.second) == sizeof(long) && copy.first + copy.second == 42);
