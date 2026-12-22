/* cf-test
purpose = "An alias declaration in a selection init-statement introduces a type for the decision variable and both branches."
clauses = ["stmt.if","stmt.select","dcl.typedef"]
mode = "run"
result = 42
years = [23,26]
*/
int main() {
    if (using Word = int; Word value = 42)
        return Word(value);
    return 1;
}
