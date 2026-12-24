/* cf-test
purpose = "Skip postconditions on an exceptional exit."
clauses = ["dcl.contract.func", "except.throw"]
mode = "run"
result = 42
years = [26]
*/
int first;
bool mark() {
  ++first;
  return true;
}
int f() pre(mark()) post(mark()) { throw 41; }
int main() {
  try {
    return f();
  } catch (int n) {
    return n + first;
  }
}
