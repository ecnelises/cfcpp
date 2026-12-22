/* cf-test
purpose = "A consteval constructor materializes the class value including a pointer to literal storage."
clauses = ["dcl.constexpr","expr.const"]
mode = "run"
result = 42
*/
struct Name {
    const char* text;
    consteval Name(const char* p) : text(p) { if (!*p) throw 1; }
};
int read(Name n) { return n.text[0]; }
int main() { return read("*"); }
