/* cf-test
purpose = "A wide bool field uses the bool value independently of its padding bits."
clauses = ["class.bit"]
mode = "run"
result = 42
*/
struct S {
  bool x : 4;
  bool y : 4;
};
int main() {
  S s{false, true};
  s.x = !s.x;
  return s.x + s.y + 40;
}
