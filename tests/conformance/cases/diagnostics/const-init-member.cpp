/* cf-test
purpose = "Default-initializing a const class requires a valid initializer for every scalar member"
clauses = ["dcl.init"]
mode = "diagnose"
code = "E.init.const"
*/
struct Point {
  int x;
};
int main() {
  const Point p; // cf-fail
}
