/* cf-test
purpose = "A qualified alias first declared after the template body is unavailable"
clauses = ["temp.res", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.type"
*/
namespace Data {}
template<class T> int f() {
  using Value = Data::Number; // cf-fail
  return sizeof(Value);
}
namespace Data { using Number = int; }
int main() { return f<void>(); }
