/* cf-test
purpose = "Distinguish two explicit variable specializations with equal bits and different types."
clauses = ["temp.expl.spec", "temp.type", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<auto V> constexpr int score = 0;
template<> constexpr int score<42> = 40;
template<> constexpr int score<42u> = 2;
int main() { return score<42u> + score<42>; }
