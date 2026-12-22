/* cf-test
purpose = "Incomparable scalar qualifiers lead to a prvalue when neither reference binds"
clauses = ["expr.cond","dcl.type.decltype"]
mode = "run"
result = 42
*/
int probe(const volatile int &) { return 0; }
int probe(int &&) { return 42; }
int main() {
  const int i = 7;
  volatile int j = 9;
  return probe(false ? i : j);
}
