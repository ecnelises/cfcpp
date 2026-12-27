/* cf-test
purpose = "Construction, nontrivial copying and destruction receive adjusted member addresses."
clauses = ["class.base.init", "class.copy.ctor", "class.dtor", "cpp.pragma"]
mode = "run"
result = 42
*/
int total;
struct Inner {
  int n;
  Inner(int v) : n(v) {}
  Inner(const Inner &o) : n(o.n + 2) {}
  ~Inner() { total += n; }
};
#pragma pack(push, 1)
struct Holder {
  char c;
  Inner member;
  Holder() : c(1), member(20) {}
};
#pragma pack(pop)
int main() {
  {
    Holder a;
    Holder b = a;
    if (b.member.n != 22)
      return 1;
  }
  return total;
}
