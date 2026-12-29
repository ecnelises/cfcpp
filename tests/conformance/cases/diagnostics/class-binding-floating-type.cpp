/* cf-test
purpose = "The type of a bit-field cannot be double."
clauses = ["class.bit"]
mode = "diagnose"
code = "E.bitfield.type"
*/
template<class T> struct Box {
  T x : 3; // cf-fail
};
int main() {
  Box<double> b{};
  return 42;
}
