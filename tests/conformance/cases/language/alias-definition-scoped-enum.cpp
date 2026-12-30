/* cf-test
purpose = "Associate the alias with a scoped enumeration of fixed underlying type."
clauses = ["dcl.enum"]
mode = "run"
result = 42
*/
using A = enum class E : unsigned char { a = 41, b };
int main() {
  A e = E::b;
  return int(e);
}
