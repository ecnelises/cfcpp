/* cf-test
purpose = "Two distinct copies of an intermediate class share their virtual ancestor."
clauses = ["class.mi"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
};
struct M : virtual V {
  int k = 1;
};
struct B : M {};
struct C : M {};
struct D : B, C {};
int main() {
  D d;
  V *p = &d;
  return p->n;
}
