/* cf-test
purpose = "Retain named static_cast restrictions when both types are dependent."
clauses = ["expr.type.conv", "expr.static.cast", "temp.inst"]
mode = "diagnose"
code = "E.sema"
*/
template<class T, class U> T convert(U u) { return static_cast<T>(u); } // cf-fail
int main() {
  int i = 42;
  return *convert<int *>(convert<unsigned long long>(&i));
}
