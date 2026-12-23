/* cf-test
purpose = "Bool fields round trip true and false independently."
clauses = ["class.bit"]
mode = "run"
result = 42
*/
struct S {
  bool valid : 1;
  bool changed : 1;
  unsigned char score : 6;
};
int main() {
  S s{true, false, 39};
  s.changed = true;
  return s.score + s.valid + 2 * s.changed;
}
