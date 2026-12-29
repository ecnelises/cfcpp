/* cf-test
purpose = "A move-only subobject deletes base copy."
clauses = ["class.copy.assign"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct Item {
  int n;
  Item &operator=(Item &&o);
};
struct B {
  Item it;
};
struct D : B {
  using B::operator=;
};
int main() {
  B b{{42}};
  D d{};
  d = b; // cf-fail
  return d.it.n;
}
