/* cf-test
purpose = "Reject an exported using-declaration naming a class with module linkage."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_state;
namespace detail {
struct item {
  int v;
};
}                          // namespace detail
export using detail::item; // cf-fail
