/* cf-test
purpose = "A constant aggregate cannot retain a thread address through a subobject."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct P {
  int *p;
};
thread_local int n;
constexpr P obj{&n}; // cf-fail
