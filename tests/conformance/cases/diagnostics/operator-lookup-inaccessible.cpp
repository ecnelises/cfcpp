/* cf-test
purpose = "Enforce access for inherited operator syntax."
clauses = ["class.access.base","over.match.oper"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
private:
  int operator+(int);
};
struct D : B {};
int main() {
  D d;
  return d + 1; // cf-fail
}
