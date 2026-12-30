/* cf-test
purpose = "Define an unscoped enum previously declared in a class."
clauses = ["dcl.enum"]
mode = "run"
result = 42
*/
struct A {
  enum E : int;
};
enum A::E : int { v = 42 };
int main() {
  enum A::E e = A::v;
  return e;
}
