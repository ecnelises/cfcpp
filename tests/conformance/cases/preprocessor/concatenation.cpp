/* cf-test
purpose = "Concatenated tokens are rescanned and form a longer identifier."
clauses = ["cpp.concat","cpp.rescan"]
mode = "constexpr"
*/
#define JOIN(a,b) a ## b
#define ANSWER 42
static_assert(JOIN(ANS, WER) == 42);
