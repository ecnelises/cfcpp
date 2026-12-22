/* cf-test
purpose = "Array deletion finishes reverse destruction on both sides of a throwing element."
clauses = ["except.ctor","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
int sequence;
struct E {
  int n;
  ~E() noexcept(false) {
    sequence = sequence * 10 + n;
    if (n == 2)
      throw 12;
  }
};
int main() {
  try {
    E *p = new E[3]{{1}, {2}, {3}};
    delete[] p;
  } catch (int x) {
    return sequence == 321 ? x + 30 : 1;
  }
  return 2;
}
