/* cf-test
purpose = "Recompute power reductions across loop back edges."
clauses = ["intro.execution", "expr.mul", "stmt.for"]
mode = "run"
result = 42
*/
unsigned f(unsigned a) {
  unsigned n = 0;
  for (unsigned i = 0; i < a; ++i)
    n += (i * 4u) % 32u + i / 4u;
  return n;
}
int main() { return f(8) == 116 && f(16) == 248 ? 42 : 1; }
