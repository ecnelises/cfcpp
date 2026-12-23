/* cf-test
purpose = "Recover a hidden class name in an elaborated type specifier."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct Value {
  int x;
};
int Value(int v) { return v; }
int main() {
  struct Value y{42};
  return Value(y.x);
}
