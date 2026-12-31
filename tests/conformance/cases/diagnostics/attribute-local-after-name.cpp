/* cf-test
purpose = "A trailing declarator attribute cannot hide an unresolved initializer."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int f(T arg) {
  T n [[maybe_unused]] = absent; // cf-fail
  return n;
}
int main() { return f(42); }
