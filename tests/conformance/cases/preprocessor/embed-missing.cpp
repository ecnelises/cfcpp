/* cf-test
purpose = "Distinguish an absent resource from an empty selection."
clauses = ["cpp.cond", "cpp.embed.gen"]
mode = "constexpr"
years = [26]
*/
#if __has_embed("not-present.bin" limit(0)) != __STDC_EMBED_NOT_FOUND__
#error missing resource
#endif
static_assert(__STDC_EMBED_EMPTY__ == 2);
