/* cf-test
purpose = "A constinit structured binding has static storage and allows later writes to its members."
clauses = ["dcl.pre", "dcl.struct.bind", "dcl.constinit"]
mode = "diagnose"
[cxx20]
code = "E.version"
[cxx23]
code = "E.version"
[cxx26]
mode = "run"
result = 42
*/
struct Point { int x, y; };
constinit auto [a, b] = Point{10, 11}; // cf-fail
int total() {
  static constinit auto [left, right] = Point{4, 5};
  return left++ + right;
}
int main() {
  a += 2;
  int x = total();
  return a + b + x + total();
}
