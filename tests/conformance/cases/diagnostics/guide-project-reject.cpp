/* cf-test
purpose = "Reject a fixed guide return type incompatible with the alias pattern."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "diagnose"
code = "E.template.deduction"
*/
template <class T> struct Storage {
  template <class U> Storage(U x) {}
};
Storage(int) -> Storage<int>;
template <class V> using Ptr = Storage<V *>;
int main() {
  Ptr p(42); // cf-fail
}
