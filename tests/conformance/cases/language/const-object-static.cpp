/* cf-test
purpose = "The destructor of an object declared const can modify that object."
clauses = ["class.dtor","dcl.type.cv"]
mode = "run"
result = 42
*/
struct Q {
  int n;
  ~Q() { n = 2; }
};
static const Q q{42};
int main() { return q.n; }
