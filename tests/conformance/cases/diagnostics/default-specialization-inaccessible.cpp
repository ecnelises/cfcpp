/* cf-test
purpose = "Diagnose a private default constructor outside its class."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  constexpr X() {}

public:
  int n = 42;
};
template<class T> constexpr T x; // cf-fail
int main() { return x<X>.n; }
