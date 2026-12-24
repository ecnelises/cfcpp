/* cf-test
purpose = "Discard a volatile bit-field value of unsigned ordinary character type."
clauses = ["basic.indet", "class.bit"]
mode = "run"
result = 42
*/
struct S {
  volatile unsigned char x : 4;
};
int main() {
  S s;
  (void)s.x;
  return 42;
}
