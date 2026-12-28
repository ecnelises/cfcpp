/* cf-test
purpose = "Reject an exported using-declaration naming an internal function inside a C++ linkage specification."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_cxxstatic;
namespace detail {
extern "C++" {
static int item(int a) { return a; }
}
}                          // namespace detail
export using detail::item; // cf-fail
