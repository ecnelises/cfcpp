/* cf-test
purpose = "Distinguish a move constructor with a defaulted trailing parameter from direct construction."
clauses = ["over.match.list", "class.copy.ctor"]
mode = "run"
result = 42
*/
struct Payload {
  int n;
  Payload(int k) : n(k) {}
};
struct Entity {
  int n;
  explicit Entity(Payload p) : n(p.n) {}
  Entity(Entity &&, int = 0) : n(3) {}
};
int main() {
  Entity value({42});
  return value.n;
}
