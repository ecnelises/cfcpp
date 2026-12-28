/* cf-test
purpose = "Keep a using-declaration alongside a direct overload in the provider namespace."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_fallback.cppm"]
mode = "run"
result = 42
*/
import semantic_using_fallback;
int main() { return API::run(4L); }
