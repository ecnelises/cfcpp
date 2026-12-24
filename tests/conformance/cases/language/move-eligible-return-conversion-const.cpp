/* cf-test
purpose = "Select a const rvalue conversion function."
clauses = ["expr.prim.id.unqual"]
mode = "run"
result = 42
years = [23, 26]
*/
struct X {
  operator int() const & { return 1; }
  operator int() const && { return 42; }
};
int f(const X a) { return a; }
int main() { return f({}); }
