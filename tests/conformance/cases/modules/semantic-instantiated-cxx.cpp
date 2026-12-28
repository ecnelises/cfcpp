/* cf-test
purpose = "Instantiate a template in an exported C++ language linkage block."
clauses = ["module.interface", "dcl.pre", "dcl.link", "temp.explicit"]
units = ["units/semantic_instantiated_cxx.cppm"]
mode = "run"
result = 42
*/
import semantic_instantiated_cxx;
int main() { return twice(21); }
