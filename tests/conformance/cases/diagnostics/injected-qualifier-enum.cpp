/* cf-test
purpose = "Do not inject an enumeration name into itself."
clauses = ["class.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
enum class E { n = 42 };
int main() { return (int)E::E::n; } // cf-fail
