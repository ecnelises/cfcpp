/* cf-test
purpose = "Reject a nested void conversion as a list element."
clauses = ["expr.type.conv"]
mode = "diagnose"
code = "E.type.conversion"
*/
int effects;
void touch() { ++effects; }
int main() {
  void{void()}; // cf-fail
  return effects == 0 ? 42 : 1;
}
