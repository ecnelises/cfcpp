/* cf-test
purpose = "Negative values are not representable in the unsigned underlying type."
clauses = ["dcl.enum","dcl.init.list"]
mode = "diagnose"
code = "E.init.narrowing"
*/
enum E : unsigned char {};
int main() {
  E e{-1}; // cf-fail
}
