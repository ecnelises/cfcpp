/* cf-test
purpose = "Two adjacent unsigned members retain independent initial values."
clauses = ["class.bit"]
mode = "run"
result = 42
*/
struct S {
  unsigned x : 5;
  unsigned y : 6;
};
int main() {
  S s{2, 40};
  return s.x + s.y;
}
