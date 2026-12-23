/* cf-test
purpose = "Allow writes through virtual and non-virtual bases of a const complete object."
clauses = ["class.mi","dcl.stc"]
mode = "run"
result = 42
*/
struct V {
  mutable int count = 1;
};
struct B : virtual V {
  mutable int b = 2;
};
struct D : B {
  mutable int a = 3;
};
int main() {
  const D d;
  d.count += 12;
  d.b += 11;
  d.a += 13;
  return d.count + d.a + d.b;
}
