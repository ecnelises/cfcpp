/* cf-test
purpose = "Define a scoped member enum outside the class."
clauses = ["dcl.enum"]
mode = "run"
result = 42
*/
struct A {
  enum class E;
};
enum class A::E { v = 42 };
int main() {
  enum A::E e = A::E::v;
  return int(e);
}
