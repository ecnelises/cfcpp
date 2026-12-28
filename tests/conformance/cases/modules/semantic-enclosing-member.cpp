/* cf-test
purpose = "Ordinary dependent types retain named refinement for a const member function template."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_member.cppm"]
mode = "run"
result = 42
*/
import semantic_enclosing_member;
int main() { return X<A, B>{}.f(0); }
