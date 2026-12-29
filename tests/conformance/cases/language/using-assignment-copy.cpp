/* cf-test
purpose = "Copy the entire derived object through its implicit assignment."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
struct B {
  int i;
};
struct D : B {
  using B::operator=;
  int j;
};
int main() {
  D d{{10}, 22};
  const D source{{18}, 24};
  D &r = d = source;
  if (&r != &d)
    return 1;
  return d.i + d.j;
}
