/* cf-test
purpose = "A named field may not have zero width after substitution."
clauses = ["class.bit"]
mode = "diagnose"
code = "E.bitfield.width"
*/
template<class T> struct Box {
  static constexpr int n = sizeof(T) - 1;
  unsigned x : n; // cf-fail
};
Box<char> b{};
int main() { return 42; }
