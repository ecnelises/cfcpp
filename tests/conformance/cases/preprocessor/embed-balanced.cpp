/* cf-test
purpose = "Keep nested bracket and brace pairs in a parameter."
clauses = ["cpp.embed.param.prefix"]
mode = "constexpr"
years = [26]
*/
constexpr int data[] = {
#embed "embed.txt" prefix([] { return 42; }(),) limit(1)
};
static_assert(data[0] == 42 && data[1] == 'A');
