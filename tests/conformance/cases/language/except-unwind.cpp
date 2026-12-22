/* cf-test
purpose = "Nested automatic objects are destroyed in reverse construction order before a handler runs."
clauses = ["except.ctor","except.handle"]
mode = "run"
result = 42
*/
int trace;
struct Watch { int id; ~Watch() { trace = trace * 10 + id; } };
void inner() { Watch second{4}; throw 3; }
int main() {
    try { Watch first{2}; inner(); }
    catch (...) { return trace; }
    return 1;
}
