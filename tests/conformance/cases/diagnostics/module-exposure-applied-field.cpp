/* cf-test
purpose = "Check an unapplied class template's dependent member type for TU-local arguments."
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_applied_field;
namespace { struct Hidden {}; }
template <class T, class U> struct Pair {};
export template <class T> struct Visible {
  Pair<Hidden, T> data; // cf-fail
};
