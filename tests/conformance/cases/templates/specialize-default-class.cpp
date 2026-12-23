/* cf-test
purpose = "An explicit specialization may omit a trailing default type."
clauses = ["temp.param", "temp.expl.spec"]
mode = "run"
result = 42
*/
template <class T, class U = int> struct Value {
  int x = 0;
};
template <> struct Value<long> {
  int x = 42;
};
int main() {
  Value<long> a;
  Value<long, int> b;
  Value<long, char> c;
  return a.x == b.x && c.x == 0 ? a.x : 1;
}
