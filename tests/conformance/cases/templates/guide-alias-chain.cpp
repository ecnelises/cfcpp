/* cf-test
purpose = "Deduce through a chain of aliases for a pointer parameter"
clauses = ["over.match.class.deduct","temp.deduct.call"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct C {
  using V = T;
  using Ptr = V *;
  T n;
  C(Ptr p) : n(*p) {}
};
int main() {
  int k = 42;
  C c(&k);
  return c.n;
}
