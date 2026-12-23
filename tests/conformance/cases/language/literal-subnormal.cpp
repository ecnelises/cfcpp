/* cf-test
purpose = "Round decimal and hexadecimal literals directly to binary32 and binary64."
clauses = ["lex.fcon"]
mode = "run"
result = 42
*/
static_assert(1.40129846e-45f == 0x1p-149f);
static_assert(2.802596928649634e-45F == 0x1p-148f);
static_assert(1e-318 == 0x0.00000000316a2p-1022);
static_assert(4.94065'64584'12465'4e-3'24 == 0x1p-1074);
static_assert(0x1.000002p-150f == 0x1p-149f);
static_assert(0x1.0000000000001p-1075 == 0x1p-1074);
// Converting through double first would round this literal to the midpoint.
static_assert(1.0000000596046447753906250000000001f == 0x1.000002p0f);
int main() {
  float x = 1.4e-45F;
  double y = 1e-318;
  return x > 0 && y > 0 ? 42 : 1;
}
