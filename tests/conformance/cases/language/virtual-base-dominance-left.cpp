/* cf-test
purpose = "A member dominates an inherited declaration in a later sibling."
clauses = ["class.mi","class.member.lookup"]
mode = "run"
result = 42
*/
struct V {
  int n = 3;
};
struct X : virtual V {
  int n = 42;
};
struct Y : virtual V {};
struct D : X, Y {};
int main() {
  D d;
  return d.n;
}
