/* cf-test
purpose = "An integral field still requires an integral width."
clauses = ["class.bit"]
mode = "diagnose"
code = "E.bitfield.width"
*/
template<class T> struct Box {
  T x : 1.0; // cf-fail
};
int main() {
  Box<int> b{};
  return 42;
}
