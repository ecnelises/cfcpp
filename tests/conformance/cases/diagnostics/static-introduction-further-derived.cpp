/* cf-test
purpose = "Reject an unqualified call across an intervening private base."
clauses = ["class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  static constexpr int f(int i) { return i + 1; }
};
struct Top : private B {};
struct Outer : Top {
  static int g() { return f(41); } // cf-fail
};
int main() { return Outer::g(); }
