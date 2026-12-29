/* cf-test
purpose = "Reject a bare qualified class template in an ordinary friend declaration before instantiation."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace n {
template<class> struct R;
}
template<class T> class Secret {
  friend struct ::n::R; // cf-fail
};
int main() { return 42; }
