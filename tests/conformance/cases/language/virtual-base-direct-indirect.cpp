/* cf-test
purpose = "A virtual parent reached directly and through another base is still unique."
clauses = ["class.mi"]
mode = "run"
result = 42
*/
struct V {
  int n = 41;
};
struct A : virtual V {};
struct D : A, virtual V {};
int main() {
  D d;
  A &a = d;
  V *v = &d;
  a.n++;
  return v->n;
}
