/* cf-test
purpose = "A floating value narrows even when it has an integer value."
clauses = ["dcl.enum","dcl.init.list"]
mode = "diagnose"
code = "E.init.narrowing"
*/
enum class E : int {};
int main() {
  E e{42.0}; // cf-fail
}
