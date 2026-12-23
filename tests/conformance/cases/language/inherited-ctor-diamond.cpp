/* cf-test
purpose = "Initialize a shared virtual base once across two inherited paths."
clauses = ["class.inhctor.init", "class.mi"]
mode = "run"
result = 42
*/
int starts = 0;
struct B {
  int x;
  B(int n) : x(n) { ++starts; }
};
struct L : virtual B {
  using B::B;
  int l = 10;
};
struct R : virtual B {
  using B::B;
  int r = 12;
};
struct D : L, R {
  using L::L;
  using R::R;
};
int main() {
  D d(20);
  return starts == 1 ? d.x + d.l + d.r : 1;
}
