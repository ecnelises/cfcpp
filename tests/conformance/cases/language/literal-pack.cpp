/* cf-test
purpose = "Numeric literal operator templates receive one character argument per digit or separator."
clauses = ["lex.ext","over.literal"]
mode = "constexpr"
*/
template<char... Digits>
constexpr int operator""_count() { return sizeof...(Digits); }
static_assert(12'345_count==6);
