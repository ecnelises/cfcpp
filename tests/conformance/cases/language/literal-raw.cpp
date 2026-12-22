/* cf-test
purpose = "A raw literal operator receives the exact sequence of source characters without the suffix."
clauses = ["lex.ext","over.literal"]
mode = "run"
result = 42
*/
constexpr int operator""_raw(const char* s) {
  return s[0]=='0' && s[1]=='x' && s[2]=='2' && s[3]=='a' && s[4]==0 ? 42 : 1;
}
int main(){ return 0x2a_raw; }
