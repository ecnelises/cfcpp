/* cf-test
purpose = "Report an unsupported prefixed parameter without including the resource."
clauses = ["cpp.cond", "cpp.embed.gen"]
mode = "constexpr"
years = [26]
*/
#if __has_embed("embed.txt" vendor::unknown) != __STDC_EMBED_NOT_FOUND__
#error expected unsupported parameter
#endif
#if __has_embed("embed.txt" vendor::unknown({[](){}})) != __STDC_EMBED_NOT_FOUND__
#error expected unsupported parameter with balanced arguments
#endif
static_assert(__STDC_EMBED_NOT_FOUND__ == 0);
