/* cf-test
purpose = "Do not apply an explicit specialization for int to an unsigned value."
clauses = ["temp.expl.spec", "temp.type", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<auto V> constexpr int score = 2;
template<> constexpr int score<42> = 40;
int main() { return score<42u> + score<42>; }
