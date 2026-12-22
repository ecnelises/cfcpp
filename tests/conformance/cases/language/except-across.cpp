/* cf-test
purpose = "Exception propagation bypasses the remainder of each interrupted call."
clauses = ["except.throw","except.handle"]
mode = "run"
result = 42
*/
int load(int x) { return x == 0 ? throw 42 : x; }
int middle(int x) { return load(x) + 1; }
int main() {
    if (middle(8) != 9) return 2;
    try { return middle(0); }
    catch (double) { return 1; }
    catch (int value) { return value; }
    catch (...) { return 3; }
}
