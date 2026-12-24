/* cf-test
purpose = "Avoid re-expanding a recursive replacement in a limit expression."
clauses = ["cpp.embed.gen", "cpp.embed.param.limit"]
mode = "constexpr"
years = [26]
*/
#define N N + 1
constexpr int data[] = {
#embed "embed.txt" limit(N)
};
static_assert(sizeof(data) == sizeof(int) && data[0] == 'A');
