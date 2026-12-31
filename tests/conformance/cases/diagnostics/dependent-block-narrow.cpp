/* cf-test
purpose = "Check narrowing against the substituted type of a local alias."
clauses = ["dcl.init.list", "dcl.typedef", "temp.inst"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<class T> int convert(T source) {
  using Number = typename T::number;
  Number value{source.value}; // cf-fail
  return value;
}
struct Record { using number = short; int value; };
int main() { return convert(Record{42}); }
