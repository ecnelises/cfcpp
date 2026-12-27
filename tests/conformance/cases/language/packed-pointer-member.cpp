/* cf-test
purpose = "A data member pointer selects the packed field of a mixed layout."
clauses = ["expr.mptr.oper", "cpp.pragma"]
mode = "run"
result = 42
*/
struct S {
  char code;
#pragma pack(push, 1)
  int a;
#pragma pack(pop)
  int b;
};
constexpr int add(S &s, int S::*p, int S::*q) {
  ++(s.*p);
  return s.*p + s.*q;
}
constexpr int test() {
  S s{0, 21, 20};
  return add(s, &S::a, &S::b);
}
static_assert(test() == 42);
int main() { return test(); }
