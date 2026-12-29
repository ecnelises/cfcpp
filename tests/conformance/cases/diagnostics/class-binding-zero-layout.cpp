/* cf-test
purpose = "A size query needs a complete class with valid bit-field widths."
clauses = ["temp.inst", "class.bit"]
mode = "diagnose"
code = "E.bitfield.width"
*/
template<class T> struct X {
  static constexpr int n = sizeof(T) - 1;
  unsigned a : n; // cf-fail
};
int main() { return sizeof(X<char>); }
