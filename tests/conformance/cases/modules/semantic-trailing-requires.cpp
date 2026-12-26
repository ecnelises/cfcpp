/* cf-test
purpose = "Semantic function templates support trailing requires-clauses including overloaded constrained templates."
clauses = ["module.interface", "temp.constr.decl"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_trailing_requires.cppm"]
*/
import semantic_trailing_requires;

static_assert(score(20) == 30);
static_assert(score(char{2}) == 4);
static_assert(safe_dbl(4) == 8);

int main() { return score(20) + score(char{2}) + safe_dbl(4); }
