/* cf-test
purpose = "Deduce the object of a compound assignment operator"
clauses = ["dcl.fct","over.binary","temp.deduct.call"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  S &operator+=(this auto &s, int y) {
    s.x += y;
    return s;
  }
};
int main() {
  S s{2};
  s += 40;
  return s.x;
}
