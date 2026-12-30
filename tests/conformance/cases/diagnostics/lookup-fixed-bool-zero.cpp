/* cf-test
purpose = "A false boolean literal cannot be used as a null pointer constant."
clauses = ["temp.dep.candidate", "conv.ptr"]
mode = "diagnose"
code = "E.overload.none"
*/
void take(int *);
int main() {
  take(false); // cf-fail
  return 42;
}
