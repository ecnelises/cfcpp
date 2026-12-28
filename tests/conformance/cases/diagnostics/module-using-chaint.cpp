/* cf-test
purpose = "Reject an exported using-declaration naming a module-linkage class reached through a second namespace."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_chaint;
namespace detail {
struct item {};
} // namespace detail
namespace middle {
using detail::item;
}
export using middle::item; // cf-fail
