/* cf-test
purpose = "A namespace cannot use an earlier friend template name."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct S {
  template<class> friend struct F;
};
namespace F { // cf-fail
} // namespace F
int main() { return 42; }
