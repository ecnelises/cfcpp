/* cf-test
purpose = "Reduce constants on either side of commutative integer operations."
clauses = ["intro.execution", "expr.mul", "expr.bit.and", "expr.or", "expr.xor"]
mode = "run"
result = 42
*/
unsigned f(unsigned x) {
  return (1u * x) + (x & ~0u) + (0u ^ x) + (~0u & x) + (0u | x) + (0u + x);
}
int main() { return f(7); }
