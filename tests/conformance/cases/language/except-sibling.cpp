/* cf-test
purpose = "An exception thrown in a handler escapes sibling handlers but can be caught by an enclosing block."
clauses = ["except.handle"]
mode = "run"
result = 42
*/
int main() {
    try {
        try { throw 7; }
        catch (int n) { throw n * 6L; }
        catch (...) { return 1; }
    } catch (long x) { return x; }
    return 2;
}
