/* cf-test
purpose = "A qualified nested type still introduces a declaration."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class T> struct B {
  using V = int;
};
int main() {
  B<int>::V n = 42;
  return n;
}
