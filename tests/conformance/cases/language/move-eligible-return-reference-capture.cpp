/* cf-test
purpose = "A reference capture of an outer variable is not eligible."
clauses = ["expr.prim.id.unqual"]
mode = "run"
result = 42
*/
struct X {
  operator int() & { return 1; }
  operator int() && { return 42; }
};
int main() {
  X a;
  return [&a]() -> int { return a; }() + 41;
}
