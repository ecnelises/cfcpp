/* cf-test
purpose = "Do not interpret an unsigned limit as a negative number."
clauses = ["cpp.embed.param.limit"]
mode = "constexpr"
years = [26]
*/
constexpr int bytes[] = {
#embed "embed.txt" limit(~0ULL)
};
static_assert(sizeof(bytes) == 8 * sizeof(int) && bytes[7] == '\n');
