/* cf-test
purpose = "Rethrowing preserves the identity and mutations of the exception object."
clauses = ["expr.throw","except.handle"]
mode = "run"
result = 42
*/
int main() {
    int* where = nullptr;
    try {
        try { throw 40; }
        catch (int& value) {
            where = &value;
            value += 2;
            throw;
        }
    } catch (const int& result) {
        return where == &result ? result : 1;
    }
}
