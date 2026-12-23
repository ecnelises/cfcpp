/* cf-test
purpose = "Extend the aggregate result lifetime to the lifetime of the reference"
clauses = ["dcl.init.list","dcl.init.ref"]
mode = "run"
result = 42
*/
struct Point {
  int x;
};
int main() {
  const Point &p{42};
  return p.x;
}
