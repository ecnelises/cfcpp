/* cf-test
purpose = "Ignore prefix and suffix parameters for an empty slice."
clauses = ["cpp.embed.param.if.empty"]
mode = "constexpr"
years = [26]
*/
constexpr int data[] = {
#embed "embed.txt" prefix(1,) limit(0) suffix(,3) if_empty(6, 7)
};
static_assert(sizeof(data) == 2 * sizeof(int) && data[0] * data[1] == 42);
