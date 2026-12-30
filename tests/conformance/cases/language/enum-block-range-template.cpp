/* cf-test
purpose = "Allow a conditional non-type argument before the range separator."
clauses = ["stmt.pre", "stmt.ranged"]
mode = "run"
result = 42
*/
template<int N> struct Key {
  int n;
};
int main() {
  Key<1> keys[] = {{40}, {2}};
  int n = 0;
  for (Key<true ? 1 : 0> k : keys)
    n += k.n;
  return n;
}
