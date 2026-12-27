/* cf-test
purpose = "Check TU-local addresses in a nested head constraint without supplying a template argument."
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_head_requires;
static int key;
export template <template <int I> requires (&key != nullptr && I > 0) // cf-fail
                 class C> struct Visible {};
