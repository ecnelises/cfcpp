/* cf-test
purpose = "Check the value range of enumerators in a for initializer."
clauses = ["stmt.pre", "dcl.enum"]
mode = "diagnose"
code = "E.enum.range"
*/
int main() {
  for (enum : unsigned char{A = 256};;) // cf-fail
    return 42;
}
