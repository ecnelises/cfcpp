/* cf-test
purpose = "Return the assigned object through a defaulted copy assignment"
clauses = ["dcl.fct","class.copy.assign","dcl.fct.def.default"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  S &operator=(this S &, const S &) = default;
};
int main() {
  S s{1};
  S t{42};
  S &r = s = t;
  return &s == &r ? s.x : 0;
}
