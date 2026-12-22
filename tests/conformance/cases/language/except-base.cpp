/* cf-test
purpose = "Handler lookup can select an unambiguous public base and preserve dynamic dispatch."
clauses = ["except.handle","class.derived"]
mode = "run"
result = 42
*/
struct Cause { virtual int code() const { return 1; } };
struct Error : Cause { int code() const override { return 42; } };
void fail() { throw Error{}; }
int main() {
    try { fail(); }
    catch (const Cause& c) { return c.code(); }
    catch (...) { return 2; }
}
