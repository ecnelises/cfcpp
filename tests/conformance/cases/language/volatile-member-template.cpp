/* cf-test
purpose = "Preserve volatile on the implicit object of an instantiated member"
clauses = ["class.mfct","dcl.type.cv","temp.deduct.call"]
mode = "run"
result = 42
*/
struct S {
  int x;
  template <class T> int sum(T n) volatile { return x + n; }
};
int main() {
  volatile S s{40};
  return s.sum(2);
}
