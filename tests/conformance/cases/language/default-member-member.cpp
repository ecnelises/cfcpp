/* cf-test
purpose = "Retain the enclosing object while initializing a nested reference member"
clauses = ["class.base.init","dcl.init.aggr"]
mode = "run"
result = 42
hosted = false
*/
struct R {
  int &ref;
};
struct S {
  int n = 41;
  R r{n};
};
int main() {
  S s{};
  s.r.ref++;
  return s.n;
}
