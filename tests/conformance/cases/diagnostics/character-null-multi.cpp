/* cf-test
purpose = "A multicharacter literal of type int is not an integer literal null pointer constant."
clauses = ["lex.ccon", "conv.ptr"]
mode = "diagnose"
code = "E.type.conversion"
*/
int main() {
  int *ptr = '\0\0'; // cf-fail
  return ptr != nullptr;
}
