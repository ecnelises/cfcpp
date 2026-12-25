/* cf-test
purpose = "A macro produced by pasting can invoke the paste helper again when its call ends in the surrounding source."
clauses = ["cpp.rescan", "cpp.concat"]
mode = "constexpr"
*/
#define JOIN_(A,B) A##B
#define JOIN(A,B) JOIN_(A,B)
#define USE_1(x) JOIN(x,_value)
constexpr int answer_value = 42;
static_assert(JOIN(USE_,1)(answer) == 42);
