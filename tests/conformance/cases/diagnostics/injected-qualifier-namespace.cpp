/* cf-test
purpose = "Do not inject a namespace name into itself."
clauses = ["class.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace X {
int n = 42;
}
int main() { return X::X::n; } // cf-fail
