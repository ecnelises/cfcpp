/* cf-test
purpose = "Initialize an aggregate temporary for a braced reference argument"
clauses = ["dcl.init.list","dcl.init.ref"]
mode = "run"
result = 42
*/
struct Point {
  int x;
};
int read(const Point &p) { return p.x; }
int main() { return read({42}); }
