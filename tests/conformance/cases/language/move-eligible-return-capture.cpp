/* cf-test
purpose = "A by-copy lambda capture remains a member access."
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
  return [a]() mutable -> int { return a; }() + 41;
}
