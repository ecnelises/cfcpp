/* cf-test
purpose = "Whitespace and macro spelling do not change an equal token sequence."
clauses = ["basic.def.odr", "basic.scope"]
mode = "run"
result = 42
units = ["units/odr-equal-tokens.cc"]
*/
struct Item{int n;};
inline int read( Item x ) { /* gap */ return x.n; }
int peer();
int main() { return peer() + read({21}); }
