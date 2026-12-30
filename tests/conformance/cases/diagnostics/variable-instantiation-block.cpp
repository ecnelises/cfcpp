/* cf-test
purpose = "Reject an explicit instantiation at block scope."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.parse"
*/
template<class T> T v = 42;
int main() {
  template int v<int>; // cf-fail
  return 42;
}
