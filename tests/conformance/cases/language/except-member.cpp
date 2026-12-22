/* cf-test
purpose = "Only already constructed subobjects are destroyed when a constructor exits by an exception."
clauses = ["except.ctor"]
mode = "run"
result = 42
*/
int trace;
struct Part { int n; ~Part() { trace = trace * 10 + n; } };
struct Whole {
    Part a;
    Part b;
    Whole() : a{2}, b{4} { throw 0; }
    ~Whole() { trace = 9; }
};
int main() {
    try { Whole w; }
    catch (int) { return trace; }
    return 1;
}
