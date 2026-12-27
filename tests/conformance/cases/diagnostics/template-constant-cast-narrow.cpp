/* cf-test
purpose = "A fixed-type cast of a placeholder argument does not move a subsequent narrowing diagnostic away from the explicit argument."
clauses = ["temp.inst", "dcl.init.list", "temp.dep.expr"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<auto N> int read() {
  auto first = static_cast<int>(N);
  unsigned char byte{N};
  return first - byte;
}
int main() { return read<300>(); } // cf-fail
