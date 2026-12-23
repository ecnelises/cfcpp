/* cf-test
purpose = "A value in the top bit of a 64-bit allocation unit does not disturb a low field."
clauses = ["class.bit","expr.bit.and"]
mode = "run"
result = 42
*/
struct S {
  unsigned long long x : 2, y : 62;
};
int main() {
  S s{2, 0x2000000000000028ULL};
  return s.x + (s.y & 255);
}
