/* cf-test
purpose = "Surround the selected resource with balanced token sequences."
clauses = ["cpp.embed.param.prefix", "cpp.embed.param.suffix"]
mode = "constexpr"
years = [26]
*/
constexpr int data[] = {
#embed "embed.txt" limit(1) prefix((2 + 4),) suffix(, (3 + 4))
};
static_assert(data[0] * data[2] == 42 && data[1] == 'A');
