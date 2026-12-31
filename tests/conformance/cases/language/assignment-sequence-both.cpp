/* cf-test
purpose = "Sequence the right conversion before obtaining a writable reference."
clauses = ["intro.execution", "expr.ass"]
mode = "run"
result = 42
[cxx26]
clauses = ["intro.execution", "expr.assign"]
*/
int calls = 0;
struct X {
  int x = 40;
  operator int &() {
    calls = calls * 10 + 1;
    return x;
  }
};
struct Y {
  operator char() {
    calls = calls * 10 + 2;
    return 2;
  }
};
int main() {
  X x;
  x += Y{};
  return calls == 21 ? x.x : calls;
}
