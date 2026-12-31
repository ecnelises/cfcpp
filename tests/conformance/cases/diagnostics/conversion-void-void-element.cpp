/* cf-test
purpose = "Reject a single void expression in a braced initializer."
clauses = ["expr.type.conv"]
mode = "diagnose"
code = "E.type.conversion"
*/
int effects;
void touch() { ++effects; }
int main() {
  void{touch()}; // cf-fail
  return effects == 1 ? 42 : 1;
}
