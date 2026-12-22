/* cf-test
purpose = "Concatenated string literals cannot have distinct user-defined suffixes."
clauses = ["lex.ext","lex.string"]
mode = "diagnose"
code = "E.literal.concat"
*/
#include <cstddef>
int operator""_one(const char*,std::size_t);
int operator""_two(const char*,std::size_t);
auto x="a"_one "b"_two; // cf-fail
