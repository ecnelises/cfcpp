/* cf-test
purpose = "Throw transfers control to a matching handler with a copy of the thrown int."
clauses = ["except.throw","except.handle"]
mode = "run"
result = 42
*/
int main() {
    try {
        throw 42;
    } catch (int value) {
        return value;
    }
}
