/* cf-test
purpose = "Distinct functions can call a non-inline target with different visible default arguments."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/odr-default-unrelated.cc"]
*/
int pick(int value = 22);
int peer();
int main() { return peer() + pick(); }
