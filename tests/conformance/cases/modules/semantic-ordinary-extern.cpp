/* cf-test
purpose = "Define an explicitly instantiated function template after its extern declaration."
clauses = ["module.reach", "temp.inst", "temp.explicit"]
units = ["units/semantic_ordinary_extern.cppm"]
mode = "run"
result = 42
*/
import semantic_ordinary_extern;
extern template int inc<int>(int);
template int inc<int>(int);
int main() { return inc(41); }
