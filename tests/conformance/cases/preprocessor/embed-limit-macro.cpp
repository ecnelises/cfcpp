/* cf-test
purpose = "Expand a resource name and a parameter list in the same scan."
clauses = ["cpp.embed.gen", "cpp.embed.param.limit", "cpp.cond"]
mode = "constexpr"
years = [26]
*/
#define SOURCE "embed.txt"
#define PARAMS limit(1 + 1) suffix(, 42)
#if __has_embed(SOURCE PARAMS) != __STDC_EMBED_FOUND__
#error expected a nonempty resource
#endif
constexpr int bytes[] = {
#embed SOURCE PARAMS
};
static_assert(bytes[0] == 'A' && bytes[1] == 'Z' && bytes[2] == 42);
