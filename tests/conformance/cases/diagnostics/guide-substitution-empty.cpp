/* cf-test
purpose = "Report a failure of deduction after removing a guide with an invalid return type."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "diagnose"
code = "E.template.deduction"
*/
template <class T> struct Holder {
  int n;
  Holder(int v) : n(v) {}
};
template <class I> Holder(I) -> Holder<typename I::type>;
int main() {
  Holder h(42); // cf-fail
  return h.n;
}
