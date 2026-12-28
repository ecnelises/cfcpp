/* cf-test
purpose = "Complete an array bound after a C++ linkage declaration imported from a module."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_objarray.cppm"]
mode = "run"
result = 42
*/
import attach_cross_objarray;
int arr[2] = {40, 2};
int main() { return arr[0] + arr[1]; }
