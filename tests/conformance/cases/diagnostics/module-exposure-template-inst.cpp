/* cf-test
purpose = "Reject a module interface function template whose body uses an anonymous-namespace type from that module"
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_template_inst;
namespace {
struct Secret {
  int v;
};
} // namespace
export template <class T> int f(T x) {
  Secret s{x}; // cf-fail
  return s.v;
}
