/* cf-test
purpose = "Diagnose a missing dependent type on the final request."
clauses = ["temp.point", "temp.dep.type"]
mode = "diagnose"
code = "E.lookup.type"
*/
template<class T> int read() {
  using Value = typename T::Type; // cf-fail
  return sizeof(Value) * 10 + 2;
}
struct Container {
  struct Key;
  inline static int n = read<Key>();
};
int main() { return Container::n; }
