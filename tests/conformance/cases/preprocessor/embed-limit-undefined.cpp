/* cf-test
purpose = "Use conditional expression rules for unknown identifiers."
clauses = ["cpp.cond", "cpp.embed.param.limit"]
mode = "constexpr"
years = [26]
*/
#if __has_embed("embed.txt" limit(MISSING)) != __STDC_EMBED_EMPTY__
#error an unknown identifier in the limit evaluates to zero
#endif
constexpr int n =
#embed "embed.txt" limit(MISSING) if_empty(42)
;
static_assert(n == 42);
