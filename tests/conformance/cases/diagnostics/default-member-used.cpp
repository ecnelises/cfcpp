/* cf-test
purpose = "A required member default instantiates dependent lookup"
clauses = ["temp.inst","class.base.init"]
mode = "diagnose"
code = "E.lookup.name"
*/
template <class T> struct Box {
  int n = T::absent; // cf-fail
};
int main() {
  Box<int> b{};
  return b.n;
}
