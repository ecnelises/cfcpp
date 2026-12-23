/* cf-test
purpose = "Return the assigned object through a defaulted move assignment"
clauses = ["dcl.fct","class.copy.assign","dcl.fct.def.default"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  S &operator=(this S &, S &&) = default;
};
int main() {
  S s{1};
  S &r = s = S{42};
  return &s == &r ? s.x : 0;
}
