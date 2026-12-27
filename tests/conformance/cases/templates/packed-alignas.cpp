/* cf-test
purpose = "A dependent alignment overrides packing, with a zero argument imposing no condition."
clauses = ["dcl.align", "temp.inst", "cpp.pragma"]
mode = "run"
result = 42
*/
#pragma pack(push, 1)
template<int N> struct Aligned { char tag; alignas(N) int n; };
#pragma pack(pop)
static_assert(sizeof(Aligned<0>) == 5 && alignof(Aligned<0>) == 1);
static_assert(sizeof(Aligned<8>) == 16 && alignof(Aligned<8>) == 8);
int main() {
  Aligned<0> a{1, 40};
  Aligned<8> b{3, 2};
  return a.n + b.n;
}
