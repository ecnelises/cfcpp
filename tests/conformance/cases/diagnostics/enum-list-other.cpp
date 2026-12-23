/* cf-test
purpose = "The source unscoped enum is checked against the range of the target enum base."
clauses = ["dcl.enum","dcl.init.list"]
mode = "diagnose"
code = "E.init.narrowing"
*/
enum A : unsigned short { H = 512 };
enum class B : unsigned char {};
int main() {
  B b{H}; // cf-fail
}
