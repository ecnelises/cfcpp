/* cf-test
purpose = "Check narrowing before binding a reference to the result"
clauses = ["dcl.init.list","dcl.init.ref"]
mode = "diagnose"
code = "E.init.narrowing"
*/
int main() {
  const int &i{42.5}; // cf-fail
}
