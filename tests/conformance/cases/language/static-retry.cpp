/* cf-test
purpose = "A block static whose initialization exited via an exception is initialized again on the next call."
clauses = ["stmt.dcl","except.throw"]
mode = "run"
result = 42
*/
int attempts = 0;
int build() {
    if (++attempts == 1) throw 3;
    return 40;
}
int get() {
    static int value = build();
    return value;
}
int main() {
    try { get(); }
    catch (int) {}
    int first = get();
    return get() == first ? first + attempts : 1;
}
