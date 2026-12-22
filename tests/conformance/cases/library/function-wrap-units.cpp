/* cf-test
purpose = "Independent translation units keep separate call thunks for distinct closure types"
clauses = ["basic.def.odr","expr.prim.lambda.closure","func.wrap.func.inv"]
mode = "run"
result = 42
hosted = true
units = ["units/call-one.cc","units/call-two.cc"]
*/
#include <functional>
int one();
int two();
int main() { return one() + two(); }
