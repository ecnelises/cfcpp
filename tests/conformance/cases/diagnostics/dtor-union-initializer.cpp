/* cf-test
purpose = "A default member initializer can make the union default constructor non-trivial and delete the C++26 destructor"
clauses = ["class.dtor","class.default.ctor"]
mode = "accept"
[cxx26]
mode = "diagnose"
code = "E.dtor.deleted"
*/
union U {
  int x = 42;
  double y;
};
int main() {
  const U u; // cf-fail
  return u.x;
}
