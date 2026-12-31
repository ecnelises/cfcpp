/* cf-test
purpose = "An unused type alias in an instantiated block still needs a valid type-id."
clauses = ["dcl.typedef", "temp.inst"]
mode = "diagnose"
code = "E.lookup.type"
*/
template<class T> int read(T x) {
  using Alias = typename T::type; // cf-fail
  return x.value;
}
struct Record { int value; };
int main() { return read(Record{42}); }
