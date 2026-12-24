/* cf-test
purpose = "Exclude volatile objects from implicit move."
clauses = ["expr.prim.id.unqual"]
mode = "run"
result = 42
*/
struct X {
  operator int() volatile & { return 42; }
  operator int() volatile && { return 1; }
};
int f() {
  volatile X a;
  return a;
}
int main() { return f(); }
