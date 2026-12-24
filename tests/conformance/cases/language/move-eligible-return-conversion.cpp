/* cf-test
purpose = "Select the rvalue conversion function of a parameter."
clauses = ["expr.prim.id.unqual"]
mode = "run"
result = 42
years = [23, 26]
*/
struct X {
  operator int() & { return 1; }
  operator int() && { return 42; }
};
int f(X a) { return a; }
int main() { return f({}); }
