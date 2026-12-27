/* cf-test
purpose = "Packed signed and unsigned bit-fields share an unaligned allocation unit."
clauses = ["class.bit", "cpp.pragma"]
mode = "run"
result = 42
*/
#pragma pack(push, 1)
struct Bits { char tag; signed a : 7; unsigned b : 9; };
#pragma pack(pop)
static_assert(sizeof(Bits) == 5 && alignof(Bits) == 1);
constexpr int read() {
  Bits b{2, -5, 44};
  b.b += 1;
  return b.tag + b.a + int(b.b);
}
static_assert(read() == 42);
int main() { return read(); }
