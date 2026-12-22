/* cf-test
purpose = "Stringization collapses intervening whitespace and retains the spelling of the argument tokens."
clauses = ["cpp.stringize"]
mode = "constexpr"
*/
#define STR(x) #x
constexpr char spelling[] = STR(X    + 1);
static_assert(sizeof(spelling) == 6 && spelling[1] == ' ' && spelling[2] == '+');
