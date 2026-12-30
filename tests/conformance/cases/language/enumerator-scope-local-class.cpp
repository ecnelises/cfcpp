/* cf-test
purpose = "Publish earlier enumerators in a local class without exporting them to the surrounding function."
clauses = ["basic.lookup.qual", "dcl.enum"]
mode = "run"
result = 42
*/
int main() {
  struct Local {
    enum { A = 40, B = Local::A + 2 };
  };
  return Local::B;
}
