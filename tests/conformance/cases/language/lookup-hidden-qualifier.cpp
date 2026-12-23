/* cf-test
purpose = "Use type-only lookup for a hidden class in a nested-name-specifier."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct Value {
  using T = int;
};
int Value(int v) { return v; }
int main() {
  Value::T x = 42;
  return Value(x);
}
