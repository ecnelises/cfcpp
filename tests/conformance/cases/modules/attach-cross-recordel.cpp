/* cf-test
purpose = "Use an elaborated type specifier as a reference to an imported type."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_recordel.cppm"]
mode = "run"
result = 42
*/
import attach_cross_recordel;
int read(struct A a) { return a.v; }
int main() { return read({42}); }
