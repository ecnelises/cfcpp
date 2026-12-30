/* cf-test
purpose = "Apply unary plus to a converted array reference."
clauses = ["over.built", "conv.array"]
mode = "run"
result = 42
*/
using A = int[2];
int buf[2] = {1, 42};
struct X {
  operator A &() const { return buf; }
};
int main() {
  int *p = +X{};
  return p[1];
}
