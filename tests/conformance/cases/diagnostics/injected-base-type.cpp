/* cf-test
purpose = "Keep distinct injected specializations ambiguous in a type context."
clauses = ["temp.local", "class.member.lookup"]
mode = "diagnose"
code = "E.class.ambiguous"
*/
template <class T> struct Base {
  T n;
};
struct Both : Base<int>, Base<short> {};
using P = Both::Base; // cf-fail
