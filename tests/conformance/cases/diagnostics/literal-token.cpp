/* cf-test
purpose = "A plus immediately following the final e belongs to the preprocessing number even inside a literal suffix."
clauses = ["lex.ppnumber","lex.pptoken","lex.ext"]
mode = "diagnose"
code = "E.literal.suffix"
*/
constexpr int operator""_double(unsigned long long n){ return n*2; }
constexpr int operator""_half(long double n){ return static_cast<int>(n/2); }
int bad=11_double+4.0e1_half; // cf-fail
