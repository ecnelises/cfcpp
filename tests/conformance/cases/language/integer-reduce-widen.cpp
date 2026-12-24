/* cf-test
purpose = "Cancel a lossless widening through a type of opposite signedness."
clauses = ["intro.execution", "conv.integral"]
mode = "run"
result = 42
*/
int f(int x) { return int((unsigned long long)x); }
unsigned g(unsigned x) { return unsigned((long long)x); }
int main() { return f(-123) == -123 && g(~0u) == ~0u ? 42 : 1; }
