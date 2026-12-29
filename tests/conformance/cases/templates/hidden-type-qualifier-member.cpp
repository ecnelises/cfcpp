/* cf-test
purpose = "A member pointer declarator can name the class hidden by a field."
clauses = ["basic.lookup.qual", "dcl.mptr"]
mode = "run"
result = 42
*/
struct M {
  int a;
};
struct X {
  int M;
  int M::*p = &::M::a;
};
int main() {
  struct M m{42};
  return m.*X{}.p;
}
