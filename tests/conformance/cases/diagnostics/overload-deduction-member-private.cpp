/* cf-test
purpose = "Check access after the template has selected its callback."
clauses = ["over.over", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  static int f(int);

public:
  static int f(char);
};
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(A::f); } // cf-fail
