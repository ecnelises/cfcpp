/* cf-test
purpose = "Treat a member function parameter as eligible."
clauses = ["expr.prim.id.unqual"]
mode = "run"
result = 42
years = [23, 26]
*/
struct A {
  int &&f(int &&r) const { return (r); }
};
int main() { return A{}.f(42); }
