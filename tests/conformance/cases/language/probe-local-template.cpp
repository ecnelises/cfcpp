/* cf-test
purpose = "Type lookahead in a template leaves the lexical scope of the surrounding block unchanged."
clauses = ["basic.scope.block", "temp.inst", "expr.type.conv"]
mode = "run"
result = 42
*/
template<class T> int select(T value) {
  int local = 42;
  {
    int local = 0;
    value += (T(local) + T(0));
  }
  return local + value;
}
int main() { return select(0); }
