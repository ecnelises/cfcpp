/* cf-test
purpose = "Do not read a discarded volatile reference returned by a function or an overloaded subscript."
clauses = ["expr.context", "expr.call"]
mode = "run"
result = 42
*/
struct S {
  volatile int member;
  int n;
  volatile int &operator[](int) {
    ++n;
    return member;
  }
};
volatile int &get(S &s) { return s[0]; }
int main() {
  S s;
  s.n = 40;
  get(s);
  (void)s[0];
  return s.n;
}
