/* cf-test
purpose = "Perform access checking only after choosing the best conversion to the destination class."
clauses = ["over.match.copy", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct A;
class B { B(A &); };
struct A { operator B() const; };
void f(B);
void test(A &a) {
  f(a); // cf-fail
}
