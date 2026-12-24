/* cf-test
purpose = "Classify a zero length slice as empty."
clauses = ["cpp.cond", "cpp.embed.param.limit"]
mode = "constexpr"
years = [26]
*/
#if __has_embed("embed.txt" limit(0)) != __STDC_EMBED_EMPTY__
#error the effective resource length must be zero
#endif
constexpr int data[] = {
#embed "embed.txt" limit(0) if_empty(42)
};
static_assert(sizeof(data) == sizeof(int) && data[0] == 42);
