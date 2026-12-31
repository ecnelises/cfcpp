/* cf-test
purpose = "Accept a template keyword immediately after the global scope operator in a declaration."
clauses = ["basic.lookup.qual", "temp.names"]
mode = "run"
result = 42
*/
template<class> struct A {
  int x = 42;
};
int main() {
  ::template A<int> v;
  return v.x;
}
