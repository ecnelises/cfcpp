/* cf-test
purpose = "Reject an exported using-declaration naming a class template with module linkage."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_box;
namespace detail {
template<class T> struct item {
  T x;
};
}                          // namespace detail
export using detail::item; // cf-fail
