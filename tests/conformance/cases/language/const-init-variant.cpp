/* cf-test
purpose = "The unique initialized member supplies the active value of a default-initialized const union"
clauses = ["dcl.init"]
mode = "run"
result = 42
*/
union U {
  int x = 42;
  double y;
  ~U() {}
};
int main() {
  const U u;
  return u.x;
}
