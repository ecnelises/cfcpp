/* cf-test
purpose = "Classify a nested block within a try statement in a return operand."
clauses = ["expr.prim.id.unqual"]
mode = "run"
result = 42
years = [23, 26]
*/
struct X {
  operator int() & { return 1; }
  operator int() && { return 42; }
};
int f(X x) {
  try {
    {
      return (x);
    }
  } catch (...) {
    return 1;
  }
}
int main() { return f({}); }
