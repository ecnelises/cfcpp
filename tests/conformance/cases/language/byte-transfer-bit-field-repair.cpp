/* cf-test
purpose = "Reestablish a full byte by writing each affected field."
clauses = ["basic.indet", "class.bit", "bit.cast"]
mode = "run"
result = 42
*/
#include <bit>
struct S {
  unsigned char a : 4, b : 4;
};
int main() {
  S s;
  unsigned char u;
  s.a = u;
  s.b = u;
  s.a = 10;
  s.b = 2;
  return std::bit_cast<unsigned char>(s);
}
