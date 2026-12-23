/* cf-test
purpose = "Keep digit separators within significand and exponent digit sequences."
clauses = ["lex.fcon", "lex.ext"]
mode = "run"
result = 42
*/
constexpr int operator""_length(const char *text) {
  int n = 0;
  while (text[n])
    ++n;
  return n;
}
static_assert(4'2.0'0e-0'0 == 42.);
static_assert(0x2'a.0'0p+0'0 == 42.);
static_assert(1'2.3'4e5'6_length == 11);
int main() { return static_cast<int>(.4'2E+0'2); }
