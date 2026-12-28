/* cf-test
purpose = "Redeclare a globally attached definition after importing the provider."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_globfn.cppm"]
mode = "run"
result = 42
*/
import attach_cross_globfn;
int inc(int);
int main() { return inc(41); }
