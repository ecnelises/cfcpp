/* cf-test
purpose = "Preserve the conditional template argument after an init-statement."
clauses = ["stmt.pre", "stmt.ranged"]
mode = "run"
result = 42
*/
template<int N> struct Key {
  int n;
};
int main() {
  Key<1> keys[] = {{42}};
  for (int n = 0; Key < true ? 1 : 0 > k : keys)
    return k.n + n;
  return 1;
}
