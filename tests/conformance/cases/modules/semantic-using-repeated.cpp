/* cf-test
purpose = "Repeated using-declarations introduce new overloads without changing earlier lookups."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_repeated.cppm"]
mode = "run"
result = 42
*/
import semantic_using_repeated;
int main() { return API::first(1) + API::run(1); }
